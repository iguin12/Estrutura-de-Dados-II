/*
 * Sistema de Gerenciamento de Senhas de Atendimento Clinico
 * Estrutura de Dados II - UDF
 *
 * Filas FIFO (circulares) independentes para cada categoria:
 *   U = Urgente (> 80 anos)
 *   P = Preferencial (gestante, lactante, PcD, obesidade,
 *       mulher >= 60, homem >= 65)
 *   N = Normal
 * Ordem de chamada: U > P > N; FIFO dentro da categoria.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILA 100
#define TAM_SENHA 8

typedef enum { URGENTE = 0, PREFERENCIAL = 1, NORMAL = 2, NUM_CATEGORIAS = 3 } Categoria;

typedef struct {
    char senha[TAM_SENHA];
    char genero;        /* 'M' ou 'F' */
    int idade;
    int gestante;
    int lactante;
    int necessidade_especial;
    int obesidade;
    Categoria categoria;
} Paciente;

typedef struct {
    Paciente itens[MAX_FILA];
    int inicio;
    int fim;
    int tamanho;
} Fila;

typedef struct {
    Fila filas[NUM_CATEGORIAS];
    int contador[NUM_CATEGORIAS];   /* numeracao sequencial por categoria */
    Paciente atual;                 /* paciente em atendimento */
    int em_atendimento;             /* 1 se ha alguem sendo atendido */
    int total_atendidos;
} Sistema;

static const char PREFIXO[NUM_CATEGORIAS] = { 'U', 'P', 'N' };
static const char *NOME_CATEGORIA[NUM_CATEGORIAS] = { "Urgente", "Preferencial", "Normal" };

/* ---------- Entrada e validacao ---------- */

void ler_linha(char *buf, int tam) {
    if (fgets(buf, tam, stdin) == NULL) {
        printf("\nEntrada encerrada. Saindo...\n");
        exit(0);
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int ler_inteiro(const char *msg, int min, int max) {
    char buf[64];
    char *fim;
    long valor;
    for (;;) {
        printf("%s", msg);
        ler_linha(buf, sizeof(buf));
        valor = strtol(buf, &fim, 10);
        if (fim != buf && *fim == '\0' && valor >= min && valor <= max)
            return (int)valor;
        printf("  Valor invalido. Informe um numero inteiro entre %d e %d.\n", min, max);
    }
}

int ler_sim_nao(const char *msg) {
    char buf[16];
    for (;;) {
        printf("%s (S/N): ", msg);
        ler_linha(buf, sizeof(buf));
        if (strlen(buf) == 1) {
            char c = (char)toupper((unsigned char)buf[0]);
            if (c == 'S') return 1;
            if (c == 'N') return 0;
        }
        printf("  Resposta invalida. Digite S ou N.\n");
    }
}

char ler_genero(void) {
    char buf[16];
    for (;;) {
        printf("Genero (M/F): ");
        ler_linha(buf, sizeof(buf));
        if (strlen(buf) == 1) {
            char c = (char)toupper((unsigned char)buf[0]);
            if (c == 'M' || c == 'F') return c;
        }
        printf("  Genero invalido. Digite M ou F.\n");
    }
}

/* ---------- Fila ---------- */

void fila_inicializar(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->tamanho = 0;
}

int fila_vazia(const Fila *f) { return f->tamanho == 0; }
int fila_cheia(const Fila *f) { return f->tamanho == MAX_FILA; }

int fila_inserir(Fila *f, Paciente p) {
    if (fila_cheia(f)) return 0;
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX_FILA;
    f->tamanho++;
    return 1;
}

int fila_remover(Fila *f, Paciente *p) {
    if (fila_vazia(f)) return 0;
    *p = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->tamanho--;
    return 1;
}

/* ---------- Sistema ---------- */

void sistema_inicializar(Sistema *s) {
    int i;
    for (i = 0; i < NUM_CATEGORIAS; i++) {
        fila_inicializar(&s->filas[i]);
        s->contador[i] = 0;
    }
    s->em_atendimento = 0;
    s->total_atendidos = 0;
}

Paciente cadastrar_paciente(void) {
    Paciente p;
    memset(&p, 0, sizeof(p));
    printf("\n--- Cadastro de paciente ---\n");
    p.genero = ler_genero();
    p.idade = ler_inteiro("Idade (0 a 130): ", 0, 130);
    if (p.genero == 'F') {
        p.gestante = ler_sim_nao("Esta gestante?");
        p.lactante = ler_sim_nao("E lactante?");
    }
    p.necessidade_especial = ler_sim_nao("Possui necessidade especial?");
    p.obesidade = ler_sim_nao("Possui condicao de obesidade?");
    return p;
}

Categoria classificar_paciente(const Paciente *p) {
    if (p->idade > 80)
        return URGENTE;
    if (p->gestante || p->lactante || p->necessidade_especial || p->obesidade ||
        (p->genero == 'F' && p->idade >= 60) ||
        (p->genero == 'M' && p->idade >= 65))
        return PREFERENCIAL;
    return NORMAL;
}

int gerar_senha(Sistema *s, Paciente *p) {
    if (s->contador[p->categoria] >= 999) return 0;
    s->contador[p->categoria]++;
    snprintf(p->senha, TAM_SENHA, "%c%03d", PREFIXO[p->categoria], s->contador[p->categoria]);
    return 1;
}

void registrar_senha(Sistema *s) {
    Paciente p = cadastrar_paciente();
    p.categoria = classificar_paciente(&p);
    if (fila_cheia(&s->filas[p.categoria])) {
        printf("\n[ERRO] Fila %s cheia. Senha nao emitida.\n", NOME_CATEGORIA[p.categoria]);
        return;
    }
    if (!gerar_senha(s, &p)) {
        printf("\n[ERRO] Limite de senhas da categoria atingido.\n");
        return;
    }
    fila_inserir(&s->filas[p.categoria], p);
    printf("\n>>> Senha emitida: %s (%s)\n", p.senha, NOME_CATEGORIA[p.categoria]);
}

/* Retorna a categoria da proxima senha, ou -1 se todas as filas estiverem vazias */
int proxima_categoria(const Sistema *s) {
    int i;
    for (i = 0; i < NUM_CATEGORIAS; i++)
        if (!fila_vazia(&s->filas[i])) return i;
    return -1;
}

void consultar_proxima(const Sistema *s) {
    int c = proxima_categoria(s);
    if (c < 0) {
        printf("\nNao ha senhas aguardando.\n");
        return;
    }
    const Fila *f = &s->filas[c];
    printf("\nProxima senha: %s (%s)\n", f->itens[f->inicio].senha, NOME_CATEGORIA[c]);
}

void chamar_paciente(Sistema *s) {
    int c;
    if (s->em_atendimento) {
        printf("\n[AVISO] A senha %s ainda esta em atendimento. Finalize-a antes de chamar outra.\n",
               s->atual.senha);
        return;
    }
    c = proxima_categoria(s);
    if (c < 0) {
        printf("\nNao ha senhas aguardando.\n");
        return;
    }
    fila_remover(&s->filas[c], &s->atual);   /* sai da fila: nao retorna */
    s->em_atendimento = 1;
    printf("\n*** CHAMANDO SENHA %s - %s ***\n", s->atual.senha, NOME_CATEGORIA[c]);
}

void mostrar_em_atendimento(const Sistema *s) {
    if (!s->em_atendimento)
        printf("\nNenhuma senha em atendimento.\n");
    else
        printf("\nEm atendimento: %s (%s) - %c, %d anos\n", s->atual.senha,
               NOME_CATEGORIA[s->atual.categoria], s->atual.genero, s->atual.idade);
}

void finalizar_atendimento(Sistema *s) {
    if (!s->em_atendimento) {
        printf("\n[AVISO] Nao ha atendimento em andamento.\n");
        return;
    }
    printf("\nAtendimento da senha %s finalizado.\n", s->atual.senha);
    s->em_atendimento = 0;
    s->total_atendidos++;
    consultar_proxima(s);   /* fila atualizada */
}

void exibir_painel(const Sistema *s) {
    int c, i, idx, exibidas = 0;
    printf("\n==================== PAINEL DE CHAMADA ====================\n");
    if (s->em_atendimento)
        printf(" Senha atual : %s\n Categoria   : %s\n", s->atual.senha,
               NOME_CATEGORIA[s->atual.categoria]);
    else
        printf(" Senha atual : ----\n Categoria   : ----\n");

    printf("-----------------------------------------------------------\n");
    printf(" Proximas senhas (ordem de chamada):\n  ");
    for (c = 0; c < NUM_CATEGORIAS; c++) {
        const Fila *f = &s->filas[c];
        for (i = 0; i < f->tamanho; i++) {
            idx = (f->inicio + i) % MAX_FILA;
            printf("%s ", f->itens[idx].senha);
            exibidas++;
        }
    }
    if (exibidas == 0) printf("(nenhuma)");
    printf("\n-----------------------------------------------------------\n");
    printf(" Em espera -> Urgente: %d | Preferencial: %d | Normal: %d\n",
           s->filas[URGENTE].tamanho, s->filas[PREFERENCIAL].tamanho, s->filas[NORMAL].tamanho);
    printf(" Total atendidos: %d\n", s->total_atendidos);
    printf("===========================================================\n");
}

void exibir_menu(void) {
    printf("\n========= SENHAS DE ATENDIMENTO CLINICO =========\n");
    printf(" 1 - Registrar nova senha\n");
    printf(" 2 - Consultar proxima senha\n");
    printf(" 3 - Chamar proximo paciente\n");
    printf(" 4 - Ver senha em atendimento\n");
    printf(" 5 - Finalizar atendimento\n");
    printf(" 6 - Exibir painel\n");
    printf(" 0 - Sair\n");
}

void executar_opcao(Sistema *s, int op) {
    switch (op) {
        case 1: registrar_senha(s); break;
        case 2: consultar_proxima(s); break;
        case 3: chamar_paciente(s); break;
        case 4: mostrar_em_atendimento(s); break;
        case 5: finalizar_atendimento(s); break;
        case 6: exibir_painel(s); break;
        default: break;
    }
}

int main(void) {
    Sistema sistema;
    int op;
    sistema_inicializar(&sistema);
    do {
        exibir_menu();
        op = ler_inteiro("Opcao: ", 0, 6);
        executar_opcao(&sistema, op);
    } while (op != 0);
    printf("Encerrando o sistema.\n");
    return 0;
}
