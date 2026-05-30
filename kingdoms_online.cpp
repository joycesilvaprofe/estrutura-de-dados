// ============================================================
//  Kingdoms Online — Refatoração de Estruturas de Dados
//  Compile: g++ -std=c++17 -o kingdoms kingdoms_online.cpp
//  Run:     ./kingdoms
// ============================================================

#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  UTILITÁRIOS
// ============================================================
void linha(char c = '-', int n = 55) {
    for (int i = 0; i < n; i++) cout << c;
    cout << '\n';
}

// ============================================================
//  PROBLEMA 1 — LOBBY COM LISTA LIGADA DINÂMICA
//
//  Antes:  Jogador lobby[100];  // trava no 101º jogador
//  Depois: Lista ligada — cada nó aloca memória com 'new'
//          sem limite fixo; cresce até acabar a RAM.
// ============================================================

struct NodoLobby {
    string      nome;
    NodoLobby*  prox;
};

class Lobby {
    NodoLobby* head;
    int        tamanho;

public:
    Lobby() : head(nullptr), tamanho(0) {}

    // Adiciona no início — O(1)
    void entrar(const string& nome) {
        NodoLobby* novo = new NodoLobby{ nome, head }; // <- heap, sem limite fixo
        head = novo;
        tamanho++;
        cout << "[LOBBY] " << nome << " entrou. Total: " << tamanho << " jogador(es).\n";
    }

    // Remove um jogador pelo nome — O(n)
    bool sair(const string& nome) {
        NodoLobby* atual = head;
        NodoLobby* ant   = nullptr;

        while (atual) {
            if (atual->nome == nome) {
                if (ant) ant->prox = atual->prox;
                else     head      = atual->prox;
                delete atual; // <- libera memória alocada no heap
                tamanho--;
                cout << "[LOBBY] " << nome << " saiu. Total: " << tamanho << " jogador(es).\n";
                return true;
            }
            ant   = atual;
            atual = atual->prox;
        }
        cout << "[LOBBY] Jogador '" << nome << "' não encontrado.\n";
        return false;
    }

    void listar() const {
        if (!head) { cout << "[LOBBY] Vazio.\n"; return; }
        cout << "[LOBBY] Jogadores (" << tamanho << "): ";
        NodoLobby* p = head;
        while (p) {
            cout << p->nome;
            if (p->prox) cout << " -> ";
            p = p->prox;
        }
        cout << " -> nullptr\n";
    }

    int tamanho_lobby() const { return tamanho; }

    // Libera toda a memória alocada
    ~Lobby() {
        NodoLobby* p = head;
        while (p) {
            NodoLobby* tmp = p->prox;
            delete p;
            p = tmp;
        }
    }
};

// ============================================================
//  PROBLEMA 2 — FILA DE LOGIN (FIFO)
//
//  Antes:  Escolha aleatória / LIFO — injusto, furada de fila
//  Depois: Queue com dois ponteiros (front/back).
//          enqueue() adiciona no fundo.
//          dequeue() remove da frente.
//          Quem chegou primeiro, entra primeiro — sempre.
// ============================================================

struct NodoFila {
    string    nome;
    NodoFila* prox;
};

class FilaLogin {
    NodoFila* front;
    NodoFila* back;
    int       tamanho;

public:
    FilaLogin() : front(nullptr), back(nullptr), tamanho(0) {}

    // Adiciona no fundo da fila — O(1)
    void enqueue(const string& nome) {
        NodoFila* novo = new NodoFila{ nome, nullptr };
        if (!back) { front = back = novo; } // fila vazia
        else       { back->prox = novo; back = novo; } // fila não vazia
        tamanho++; // incrementa o tamanho da fila
        cout << "[FILA] " << nome << " entrou na fila. Posição: " << tamanho << ".\n";
    }

    // Remove da frente — O(1) — sempre o mais antigo
    string dequeue() {
        if (!front) {
            cout << "[FILA] Fila vazia — ninguém esperando.\n";
            return "";
        }
        string nome  = front->nome;
        NodoFila* tmp = front;
        front = front->prox;
        if (!front) back = nullptr;
        delete tmp; // <- libera memória alocada no heap
        tamanho--;
        cout << "[FILA] " << nome << " saiu da fila e entrou no servidor.\n";
        return nome;
    }

    // Espiar quem é o próximo sem remover — O(1)
    string peek() const {
        return front ? front->nome : "";
    }

    bool vazia() const { return front == nullptr; }

    void listar() const {
        if (!front) { cout << "[FILA] Vazia.\n"; return; }
        cout << "[FILA] Ordem de entrada (front -> back): ";
        NodoFila* p = front;
        while (p) {
            cout << p->nome;
            if (p->prox) cout << " -> ";
            p = p->prox;
        }
        cout << '\n';
    }

    ~FilaLogin() {
        NodoFila* p = front;
        while (p) {
            NodoFila* tmp = p->prox;
            delete p;
            p = tmp;
        }
    }
};

// ============================================================
//  PROBLEMA 3 — HISTÓRICO DE JOGADAS (PILHA / STACK)
//
//  Antes:  Implementação lenta e confusa sem ordem inversa
//  Depois: Stack com ponteiro 'top'.
//          push() empilha a ação realizada — O(1).
//          pop()  remove o topo (última jogada) — O(1).
//          peek() consulta sem remover — O(1).
// ============================================================

struct NodoPilha {
    string     acao;
    NodoPilha* prox;
};

class HistoricoJogadas {
    NodoPilha* top;
    int        profundidade;

public:
    HistoricoJogadas() : top(nullptr), profundidade(0) {}

    // Registra uma jogada — O(1)
    void push(const string& acao) {
        NodoPilha* novo = new NodoPilha{ acao, top };
        top = novo;
        profundidade++;
        cout << "[PILHA] Jogada registrada: \"" << acao << "\" (profundidade: " << profundidade << ")\n";
    }

    // Desfaz a última jogada — O(1)
    string pop() {
        if (!top) {
            cout << "[PILHA] Nada para desfazer.\n";
            return "";
        }
        string acao   = top->acao;
        NodoPilha* tmp = top;
        top = top->prox;
        delete tmp;
        profundidade--;
        cout << "[PILHA] Desfeito: \"" << acao << "\" (profundidade: " << profundidade << ")\n";
        return acao;
    }

    // Consulta a última jogada sem desfazer — O(1)
    string peek() const {
        return top ? top->acao : "";
    }

    bool vazia() const { return top == nullptr; }

    void listar() const {
        if (!top) { cout << "[PILHA] Histórico vazio.\n"; return; }
        cout << "[PILHA] Histórico (topo = última jogada):\n";
        NodoPilha* p = top;
        int i = 1;
        while (p) {
            cout << "  " << i++ << ". " << p->acao;
            if (p == top) cout << "  <- TOPO (última jogada)";
            cout << '\n';
            p = p->prox;
        }
    }

    ~HistoricoJogadas() {
        NodoPilha* p = top;
        while (p) {
            NodoPilha* tmp = p->prox;
            delete p;
            p = tmp;
        }
    }
};

// ============================================================
//  MAIN — DEMONSTRAÇÃO DAS TRÊS ESTRUTURAS
// ============================================================

int main() {
    cout << "\n";
    linha('=');
    cout << "  KINGDOMS ONLINE — Teste das Estruturas de Dados\n";
    linha('=');

    // ----------------------------------------------------------
    //  TESTE 1: LOBBY (Lista Ligada Dinâmica)
    // ----------------------------------------------------------
    cout << "\n[TESTE 1] Lobby com Lista Ligada Dinâmica\n";
    linha();

    Lobby lobby;
    lobby.entrar("Arthur");
    lobby.entrar("Merlin");
    lobby.entrar("Guinevere");
    lobby.entrar("Lancelot");
    lobby.entrar("Percival");
    lobby.listar();

    lobby.sair("Merlin");
    lobby.listar();

    // Demonstra que não há limite de 100
    cout << "\n[LOBBY] Adicionando mais 5 jogadores (sem travar)...\n";
    for (int i = 1; i <= 5; i++) //  lobby já tinha 4 jogadores e continuou crescendo sem nenhum travamento
        lobby.entrar("Extra" + to_string(i));
    lobby.listar();

    // ----------------------------------------------------------
    //  TESTE 2: FILA DE LOGIN (FIFO)
    // ----------------------------------------------------------
    cout << "\n[TESTE 2] Fila de Login FIFO\n";
    linha();

    FilaLogin fila;
    fila.enqueue("Ragnar");
    fila.enqueue("Bjorn");
    fila.enqueue("Floki");
    fila.enqueue("Lagertha");
    fila.enqueue("Ivar");
    fila.listar();

    cout << "\n[FILA] Próximo da fila: " << fila.peek() << "\n\n";

    // Deixa entrar 3 jogadores — ordem garantida
    fila.dequeue();
    fila.dequeue();
    fila.dequeue();

    fila.listar();

    // ----------------------------------------------------------
    //  TESTE 3: HISTÓRICO (Pilha / Stack)
    // ----------------------------------------------------------
    cout << "\n[TESTE 3] Histórico de Jogadas com Pilha\n";
    linha();

    HistoricoJogadas historico;
    historico.push("Construiu aldeia em (3,7)");
    historico.push("Recrutou 50 arqueiros");
    historico.push("Atacou castelo inimigo");
    historico.push("Forjou aliança com Saxões");
    historico.push("Construiu catapulta");

    cout << "\n";
    historico.listar();

    cout << "\n[PILHA] Última jogada: \"" << historico.peek() << "\"\n\n";

    // Desfaz as últimas 3 jogadas
    historico.pop();
    historico.pop();
    historico.pop();

    cout << "\n";
    historico.listar();

    // ----------------------------------------------------------
    //  RESUMO
    // ----------------------------------------------------------
    cout << "\n";
    linha('=');
    cout << "  RESUMO DAS SOLUÇÕES\n";
    linha('=');
    cout << "  Problema 1 (Lobby)   -> Lista Ligada Dinamica  | O(1) insert/remove\n";
    cout << "  Problema 2 (Login)   -> Fila FIFO              | O(1) enqueue/dequeue\n";
    cout << "  Problema 3 (Desfaz)  -> Pilha LIFO             | O(1) push/pop/peek\n";
    linha('=');
    cout << "\n";

    return 0;
    // Todos os destrutores liberam a memória automaticamente ao sair do escopo
}
