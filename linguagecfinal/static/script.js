// API URLs
const API_BASE = '/api';

// Elements
const contactForm = document.getElementById('contactForm');
const clearBtn = document.getElementById('clearBtn');
const tableBody = document.getElementById('tableBody');
const contactCount = document.getElementById('contactCount');
const messageDiv = document.getElementById('message');
const editModal = document.getElementById('editModal');
const editForm = document.getElementById('editForm');
const closeBtn = document.querySelector('.close');
const cancelBtn = document.getElementById('cancelBtn');
const sortBtns = document.querySelectorAll('.btn-sort');

// Initialize
document.addEventListener('DOMContentLoaded', () => {
    loadContacts();
    setupEventListeners();
});

function setupEventListeners() {
    contactForm.addEventListener('submit', addContact);
    clearBtn.addEventListener('click', clearForm);
    editForm.addEventListener('submit', updateContact);
    closeBtn.addEventListener('click', closeModal);
    cancelBtn.addEventListener('click', closeModal);
    sortBtns.forEach(btn => btn.addEventListener('click', sortContacts));
    
    window.addEventListener('click', (e) => {
        if (e.target === editModal) closeModal();
    });
}

async function loadContacts() {
    try {
        const response = await fetch(`${API_BASE}/contacts`);
        const contacts = await response.json();
        displayContacts(contacts);
    } catch (error) {
        showMessage('Erro ao carregar contatos', 'error');
        console.error('Error:', error);
    }
}

function displayContacts(contacts) {
    tableBody.innerHTML = '';
    
    if (contacts.length === 0) {
        tableBody.innerHTML = '<tr><td colspan="6" class="empty">Nenhum contato adicionado</td></tr>';
        contactCount.textContent = '0';
        return;
    }

    contacts.forEach(contact => {
        const row = document.createElement('tr');
        row.innerHTML = `
            <td>${contact.id}</td>
            <td>${contact.nome}</td>
            <td>${contact.email}</td>
            <td>${contact.telefone}</td>
            <td>${contact.idade}</td>
            <td>
                <div class="action-buttons">
                    <button class="btn-edit" onclick="openEditModal(${contact.id}, '${contact.nome}', '${contact.email}', '${contact.telefone}', ${contact.idade})">✏️ Editar</button>
                    <button class="btn-delete" onclick="deleteContact(${contact.id})">🗑️ Excluir</button>
                </div>
            </td>
        `;
        tableBody.appendChild(row);
    });

    contactCount.textContent = contacts.length;
}

async function addContact(e) {
    e.preventDefault();

    const id = parseInt(document.getElementById('id').value);
    const nome = document.getElementById('nome').value.trim();
    const email = document.getElementById('email').value.trim();
    const telefone = document.getElementById('telefone').value.trim();
    const idade = parseInt(document.getElementById('idade').value);

    // Validação básica
    if (!nome || !email || !telefone || !idade) {
        showMessage('Preencha todos os campos!', 'error');
        return;
    }

    if (nome.length === 0) {
        showMessage('Nome não pode estar vazio!', 'error');
        return;
    }

    // Validar que o nome contém apenas letras e espaços
    if (!/^[a-zA-Z\s]+$/.test(nome)) {
        showMessage('Nome deve conter apenas letras!', 'error');
        return;
    }

    if (!email.includes('@') || !email.includes('.')) {
        showMessage('Email inválido!', 'error');
        return;
    }

    if (!/^[\d\s\-()]*$/.test(telefone) || telefone.length === 0) {
        showMessage('Telefone deve conter apenas números e símbolos como - ( )', 'error');
        return;
    }

    if (idade < 1 || idade > 150) {
        showMessage('Idade deve estar entre 1 e 150!', 'error');
        return;
    }

    try {
        const response = await fetch(`${API_BASE}/contacts`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({ id, nome, email, telefone, idade })
        });

        if (response.ok) {
            showMessage('✅ Contato adicionado com sucesso!', 'success');
            clearForm();
            loadContacts();
        } else {
            const error = await response.json();
            showMessage(`❌ ${error.error}`, 'error');
        }
    } catch (error) {
        showMessage('Erro ao adicionar contato', 'error');
        console.error('Error:', error);
    }
}

function clearForm() {
    contactForm.reset();
    document.getElementById('id').focus();
}

function openEditModal(id, nome, email, telefone, idade) {
    document.getElementById('editId').value = id;
    document.getElementById('editNome').value = nome;
    document.getElementById('editEmail').value = email;
    document.getElementById('editTelefone').value = telefone;
    document.getElementById('editIdade').value = idade;
    editModal.style.display = 'block';
}

function closeModal() {
    editModal.style.display = 'none';
    editForm.reset();
}

async function updateContact(e) {
    e.preventDefault();

    const id = parseInt(document.getElementById('editId').value);
    const nome = document.getElementById('editNome').value.trim();
    const email = document.getElementById('editEmail').value.trim();
    const telefone = document.getElementById('editTelefone').value.trim();
    const idade = parseInt(document.getElementById('editIdade').value);

    try {
        const response = await fetch(`${API_BASE}/contacts/${id}`, {
            method: 'PUT',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({ id, nome, email, telefone, idade })
        });

        if (response.ok) {
            showMessage('✅ Contato atualizado com sucesso!', 'success');
            closeModal();
            loadContacts();
        } else {
            showMessage('❌ Erro ao atualizar contato', 'error');
        }
    } catch (error) {
        showMessage('Erro ao atualizar contato', 'error');
        console.error('Error:', error);
    }
}

async function deleteContact(id) {
    if (!confirm(`Tem certeza que deseja excluir o contato ${id}?`)) {
        return;
    }

    try {
        const response = await fetch(`${API_BASE}/contacts/${id}`, {
            method: 'DELETE'
        });

        if (response.ok) {
            showMessage('✅ Contato excluído com sucesso!', 'success');
            loadContacts();
        } else {
            showMessage('❌ Erro ao excluir contato', 'error');
        }
    } catch (error) {
        showMessage('Erro ao excluir contato', 'error');
        console.error('Error:', error);
    }
}

async function sortContacts(e) {
    const field = e.target.getAttribute('data-field');
    try {
        const response = await fetch(`${API_BASE}/contacts/sort/${field}`);
        const contacts = await response.json();
        displayContacts(contacts);
        showMessage(`✅ Ordenado por ${field}!`, 'success');
    } catch (error) {
        showMessage('Erro ao ordenar contatos', 'error');
        console.error('Error:', error);
    }
}

function showMessage(text, type) {
    messageDiv.textContent = text;
    messageDiv.className = `message ${type}`;
    
    setTimeout(() => {
        messageDiv.className = 'message';
    }, 4000);
}
