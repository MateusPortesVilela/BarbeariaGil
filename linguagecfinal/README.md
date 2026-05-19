# 📋 Gerenciador de Contatos - IDE Web

Uma interface web moderna para gerenciar contatos com um design intuitivo e responsivo.

## 🚀 Como Usar

### 1️⃣ **Instalar Dependências**

```bash
pip install -r requirements.txt
```

### 2️⃣ **Iniciar o Servidor**

```bash
python server.py
```

O servidor iniciará em `http://localhost:5000`

### 3️⃣ **Acessar a Interface**

Abra seu navegador e acesse:
```
http://localhost:5000
```

## ✨ Funcionalidades

✅ **Adicionar Contato** - Crie novos contatos com ID, nome, email, telefone e idade
✅ **Listar Contatos** - Visualize todos os contatos em uma tabela clara
✅ **Editar Contato** - Modifique informações de contatos existentes
✅ **Excluir Contato** - Remova contatos com confirmação
✅ **Ordenar** - Organize contatos por ID, Nome, Email, Telefone ou Idade
✅ **Persistência** - Os dados são salvos em `dados.txt`
✅ **Validações** - Validação automática de email, telefone e campos obrigatórios

## 📁 Estrutura do Projeto

```
linguagecfinal/
├── main.c                 # Programa original em C
├── server.py              # Servidor Flask
├── requirements.txt       # Dependências Python
├── dados.txt              # Arquivo de dados (gerado automaticamente)
├── templates/
│   └── index.html         # Interface HTML
└── static/
    ├── style.css          # Estilos CSS
    └── script.js          # JavaScript da interface
```

## 🎨 Validações

- **Nome**: Apenas letras e espaços
- **Email**: Deve conter @ e .
- **Telefone**: Apenas números e símbolos (- ( ) espaço)
- **Idade**: Entre 1 e 150 anos
- **ID**: Não pode ser duplicado

## 📊 API Endpoints

| Método | Endpoint | Descrição |
|--------|----------|-----------|
| GET | `/api/contacts` | Lista todos os contatos |
| POST | `/api/contacts` | Adiciona novo contato |
| GET | `/api/contacts/<id>` | Busca contato por ID |
| PUT | `/api/contacts/<id>` | Atualiza contato |
| DELETE | `/api/contacts/<id>` | Deleta contato |
| GET | `/api/contacts/sort/<field>` | Ordena contatos |

## 🛠️ Requisitos

- Python 3.7+
- Flask 2.3.0

## 📝 Exemplo de Uso

1. Preencha o formulário com os dados
2. Clique em "➕ Adicionar"
3. O contato aparecerá na tabela
4. Use "✏️ Editar" para modificar
5. Use "🗑️ Excluir" para remover
6. Clique nos botões "Ordenar por:" para reorganizar

## 🎯 Comparação com o Programa Original

| Feature | main.c | IDE Web |
|---------|--------|---------|
| Interface | Terminal | Web Moderna |
| Visual | Texto | Tabela com cores |
| Interatividade | Menu texto | Botões e Formulário |
| Edição | Modal no terminal | Modal visual |
| Ordenação | 5 opções | 5 opções |
| Persistência | Arquivo | Arquivo |
| Compatibilidade | C puro | Multiplataforma |

---

**Desenvolvido com ❤️ usando Flask e JavaScript**
