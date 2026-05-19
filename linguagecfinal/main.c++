#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ================= ESTRUTURA =================
typedef struct No {
    int id;
    char nome[100];
    char email[100];
    char telefone[20];
    int idade;
    struct No* prox;
} No;

No* lista = NULL;

// ================= VALIDAÇÕES =================
int nomeValido(char nome[]) {
    if (strlen(nome) == 0) return 0;
    for (int i = 0; nome[i]; i++) {
        if (!((nome[i] >= 'A' && nome[i] <= 'Z') ||
              (nome[i] >= 'a' && nome[i] <= 'z') ||
              nome[i] == ' ')) return 0;
    }
    return 1;
}

int emailValido(char email[]) {
    return (strchr(email, '@') && strchr(email, '.'));
}

int soNumeros(char str[]) {
    for (int i = 0; str[i]; i++) {
        if (str[i] < '0' || str[i] > '9') return 0;
    }
    return 1;
}

int lerInt(char msg[]) {
    char buffer[100];
    int valor;
    char extra;

    while (1) {
        printf("%s", msg);
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d %c", &valor, &extra) == 1) return valor;
        printf("Numero invalido!\n");
    }
}

// ================= FUNÇÕES =================
No* criarNo(int id, char nome[], char email[], char telefone[], int idade) {
    No* novo = (No*) malloc(sizeof(No));
    novo->id = id;
    strcpy(novo->nome, nome);
    strcpy(novo->email, email);
    strcpy(novo->telefone, telefone);
    novo->idade = idade;
    novo->prox = NULL;
    return novo;
}

No* buscar(int id) {
    No* temp = lista;
    while (temp) {
        if (temp->id == id) return temp;
        temp = temp->prox;
    }
    return NULL;
}

void inserir() {
    int id = lerInt("ID: ");

    if (buscar(id)) {
        printf("ID ja existe!\n");
        return;
    }

    char nome[100], email[100], telefone[20];
    int idade;

    do {
        printf("Nome: ");
        fgets(nome, 100, stdin);
        nome[strcspn(nome, "\n")] = 0;
    } while (!nomeValido(nome));

    do {
        printf("Email: ");
        fgets(email, 100, stdin);
        email[strcspn(email, "\n")] = 0;
    } while (!emailValido(email));

    do {
        printf("Telefone: ");
        fgets(telefone, 20, stdin);
        telefone[strcspn(telefone, "\n")] = 0;
    } while (!soNumeros(telefone));

    idade = lerInt("Idade: ");

    No* novo = criarNo(id, nome, email, telefone, idade);
    novo->prox = lista;
    lista = novo;

    printf("Inserido com sucesso!\n");
}

void listar() {
    if (!lista) {
        printf("Lista vazia!\n");
        return;
    }

    No* temp = lista;
    while (temp) {
        printf("\nID: %d\nNome: %s\nEmail: %s\nTelefone: %s\nIdade: %d\n",
               temp->id, temp->nome, temp->email, temp->telefone, temp->idade);
        temp = temp->prox;
    }
}

void alterar() {
    int id = lerInt("ID para alterar: ");
    No* n = buscar(id);

    if (!n) {
        printf("Nao encontrado!\n");
        return;
    }

    do {
        printf("Novo nome: ");
        fgets(n->nome, 100, stdin);
        n->nome[strcspn(n->nome, "\n")] = 0;
    } while (!nomeValido(n->nome));

    do {
        printf("Novo email: ");
        fgets(n->email, 100, stdin);
        n->email[strcspn(n->email, "\n")] = 0;
    } while (!emailValido(n->email));

    do {
        printf("Novo telefone: ");
        fgets(n->telefone, 20, stdin);
        n->telefone[strcspn(n->telefone, "\n")] = 0;
    } while (!soNumeros(n->telefone));

    n->idade = lerInt("Nova idade: ");

    printf("Alterado com sucesso!\n");
}

void excluir() {
    int id = lerInt("ID para excluir: ");
    No *temp = lista, *ant = NULL;

    while (temp && temp->id != id) {
        ant = temp;
        temp = temp->prox;
    }

    if (!temp) {
        printf("Nao encontrado!\n");
        return;
    }

    if (!ant) lista = temp->prox;
    else ant->prox = temp->prox;

    free(temp);
    printf("Excluido com sucesso!\n");
}

// ================= ORDENAÇÕES =================
void trocar(No* a, No* b) {
    No temp = *a;
    int id = a->id;
    char nome[100], email[100], telefone[20];
    int idade = a->idade;

    strcpy(nome, a->nome);
    strcpy(email, a->email);
    strcpy(telefone, a->telefone);

    a->id = b->id;
    strcpy(a->nome, b->nome);
    strcpy(a->email, b->email);
    strcpy(a->telefone, b->telefone);
    a->idade = b->idade;

    b->id = id;
    strcpy(b->nome, nome);
    strcpy(b->email, email);
    strcpy(b->telefone, telefone);
    b->idade = idade;
}

void ordenar(int campo) {
    for (No* i = lista; i; i = i->prox) {
        for (No* j = i->prox; j; j = j->prox) {
            int cond = 0;

            switch(campo) {
                case 1: cond = i->id > j->id; break;
                case 2: cond = strcmp(i->nome, j->nome) > 0; break;
                case 3: cond = strcmp(i->email, j->email) > 0; break;
                case 4: cond = strcmp(i->telefone, j->telefone) > 0; break;
                case 5: cond = i->idade > j->idade; break;
            }

            if (cond) trocar(i, j);
        }
    }
    printf("Ordenado!\n");
}

// ================= ARQUIVO =================
void salvar() {
    FILE* f = fopen("dados.txt", "w");
    if (!f) {
        printf("Erro ao salvar!\n");
        return;
    }

    No* temp = lista;
    while (temp) {
        fprintf(f, "%d;%s;%s;%s;%d\n", temp->id, temp->nome, temp->email, temp->telefone, temp->idade);
        temp = temp->prox;
    }

    fclose(f);
    printf("Salvo com sucesso!\n");
}

void limparLista() {
    No* temp;
    while (lista) {
        temp = lista;
        lista = lista->prox;
        free(temp);
    }
}

void carregar() {
    FILE* f = fopen("dados.txt", "r");
    if (!f) return;

    limparLista();

    int id, idade;
    char nome[100], email[100], telefone[20];

    while (fscanf(f, "%d;%[^;];%[^;];%[^;];%d\n", &id, nome, email, telefone, &idade) != EOF) {
        No* novo = criarNo(id, nome, email, telefone, idade);
        novo->prox = lista;
        lista = novo;
    }

    fclose(f);
    printf("Dados carregados!\n");
}

// ================= MENU =================
int main() {
    int op;
    carregar();

    do {
        printf("\n1 Inserir\n2 Listar\n3 Buscar\n4 Alterar\n5 Excluir\n6 Ordenar\n7 Salvar\n8 Carregar\n0 Sair\n");
        op = lerInt("Escolha: ");

        switch(op) {
            case 1: inserir(); break;
            case 2: listar(); break;
            case 3: {
                int id = lerInt("ID: ");
                No* n = buscar(id);
                if (n) printf("Nome: %s\n", n->nome);
                else printf("Nao encontrado!\n");
                break;
            }
            case 4: alterar(); break;
            case 5: excluir(); break;
            case 6: {
                printf("1-ID 2-Nome 3-Email 4-Telefone 5-Idade\n");
                int c = lerInt("Campo: ");
                ordenar(c);
                break;
            }
            case 7: salvar(); break;
            case 8: carregar(); break;
        }
    } while (op != 0);

    salvar();
    limparLista();
    return 0;
}
