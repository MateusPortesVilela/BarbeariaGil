from fastapi import FastAPI
from fastapi.staticfiles import StaticFiles
from fastapi.responses import FileResponse
import os
import json
from pathlib import Path

app = FastAPI()

DATA_FILE = "dados.txt"

def load_contacts():
    """Carrega contatos do arquivo dados.txt"""
    contacts = []
    if os.path.exists(DATA_FILE):
        try:
            with open(DATA_FILE, 'r', encoding='utf-8') as f:
                for line in f:
                    line = line.strip()
                    if line:
                        parts = line.split(';')
                        if len(parts) == 5:
                            contacts.append({
                                'id': int(parts[0]),
                                'nome': parts[1],
                                'email': parts[2],
                                'telefone': parts[3],
                                'idade': int(parts[4])
                            })
        except:
            pass
    return contacts

def save_contacts(contacts):
    """Salva contatos no arquivo dados.txt"""
    with open(DATA_FILE, 'w', encoding='utf-8') as f:
        for c in contacts:
            f.write(f"{c['id']};{c['nome']};{c['email']};{c['telefone']};{c['idade']}\n")

@app.get('/')
def index():
    return FileResponse('templates/index.html')

@app.get('/api/contacts')
def get_contacts():
    return load_contacts()

@app.post('/api/contacts')
def add_contact(data: dict):
    contacts = load_contacts()
    
    # Valida ID duplicado
    if any(c['id'] == data['id'] for c in contacts):
        return {'error': 'ID já existe'}, 400
    
    # Valida dados
    if not data['nome'] or not data['email'] or not data['telefone']:
        return {'error': 'Preencha todos os campos'}, 400
    
    if '@' not in data['email'] or '.' not in data['email']:
        return {'error': 'Email inválido'}, 400
    
    if not data['telefone'].replace('-', '').replace('(', '').replace(')', '').replace(' ', '').isdigit():
        return {'error': 'Telefone deve conter apenas números e símbolos como - ( )'}, 400
    
    contacts.append(data)
    save_contacts(contacts)
    return data, 201

@app.get('/api/contacts/{contact_id}')
def get_contact(contact_id: int):
    contacts = load_contacts()
    contact = next((c for c in contacts if c['id'] == contact_id), None)
    if not contact:
        return {'error': 'Contato não encontrado'}, 404
    return contact

@app.put('/api/contacts/{contact_id}')
def update_contact(contact_id: int, data: dict):
    contacts = load_contacts()
    contact = next((c for c in contacts if c['id'] == contact_id), None)
    
    if not contact:
        return {'error': 'Contato não encontrado'}, 404
    
    contact.update(data)
    save_contacts(contacts)
    return contact

@app.delete('/api/contacts/{contact_id}')
def delete_contact(contact_id: int):
    contacts = load_contacts()
    contacts = [c for c in contacts if c['id'] != contact_id]
    save_contacts(contacts)
    return {'message': 'Deletado com sucesso'}, 200

@app.get('/api/contacts/sort/{field}')
def sort_contacts(field: str):
    contacts = load_contacts()
    if field == 'id':
        contacts.sort(key=lambda x: x['id'])
    elif field == 'nome':
        contacts.sort(key=lambda x: x['nome'])
    elif field == 'email':
        contacts.sort(key=lambda x: x['email'])
    elif field == 'telefone':
        contacts.sort(key=lambda x: x['telefone'])
    elif field == 'idade':
        contacts.sort(key=lambda x: x['idade'])
    return contacts

# Serve static files
app.mount('/static', StaticFiles(directory='static'), name='static')

if __name__ == '__main__':
    import uvicorn
    uvicorn.run(app, host='0.0.0.0', port=5000)
