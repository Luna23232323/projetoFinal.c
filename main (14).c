/*
===========================================================================
===================
Projeto Final - Sistema de Gerenciamento da Billy Gym
Disciplina: LPR1

Objetivo: Cadastro de alunos, troca de planos e registro de pagamentos.

   Integrantes: 
Julia Grazielle
Lucrécia Calombe

=============================================================================
==================
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== CORES ANSI ========== */

#define COR_RESET    "\033[0m"
#define COR_VERDE    "\033[1;32m"
#define COR_VERMELHO "\033[1;31m"
#define COR_AMARELO  "\033[1;33m"
#define COR_ROSA     "\033[1;35m"
#define COR_BRANCO   "\033[1;37m"

#define OK(msg)   printf(COR_VERDE   "  [OK] " COR_RESET msg)
#define ERRO(msg) printf(COR_VERMELHO "  [!] "  COR_RESET msg)
#define AVISO(msg) printf(COR_AMARELO  "  [~] " COR_RESET msg)

/* ========== CONSTANTES ========== */

#define MAX_ALUNOS     100
#define MAX_PAGAMENTOS 500
#define MAX_NOME       60
#define MAX_EMAIL      60
#define MAX_TELEFONE   20
#define MAX_DATA       11
#define NUM_PLANOS     4

/* ========== ESTRUTURAS ========== */

typedef struct {
    int  id;
    char nome[MAX_NOME];
    char email[MAX_EMAIL];
    char telefone[MAX_TELEFONE];
    char dataMatricula[MAX_DATA];
    int  planoId;   /* 1=Mensal Basico  2=Mensal Plus  3=Trimestral  4=Semestral */
    int  status;    /* 0=Ativo  1=Inativo  2=Inadimplente */
} Aluno;

typedef struct {
    int   id;
    int   alunoId;
    float valor;
    int   status;          /* 0=Pago  1=Pendente  2=Atrasado */
    char  data[MAX_DATA];
    int   formaPagamento;  /* 0=Dinheiro  1=PIX  2=Cartao Debito  3=Cartao Credito  -1=Nenhuma */
} Pagamento;

/* ========== DADOS GLOBAIS ========== */

Aluno     alunos[MAX_ALUNOS];
Pagamento pagamentos[MAX_PAGAMENTOS];
int       totalAlunos     = 0;
int       totalPagamentos = 0;
int       proximoIdAluno  = 1;
int       proximoIdPag    = 1;

/* ========== TABELAS ========== */

const char *nomesPlanos[NUM_PLANOS] = {
    "Mensal Basico  (R$  89,90 / 30 dias)",
    "Mensal Plus    (R$ 129,90 / 30 dias)",
    "Trimestral     (R$ 299,70 / 90 dias)",
    "Semestral      (R$ 539,40 /180 dias)"
};

const float valoresPlanos[NUM_PLANOS] = { 89.90f, 129.90f, 299.70f, 539.40f };

const char *nomesStatus[3]    = { "Ativo", "Inativo", "Inadimplente" };
const char *nomesPagStatus[3] = { "Pago", "Pendente", "Atrasado" };
const char *nomesForma[4]     = { "Dinheiro", "PIX", "Cartao Debito", "Cartao Credito" };

/* ========== UTILITARIOS ========== */

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar(void) {
    printf(COR_AMARELO "\n  Pressione ENTER para continuar..." COR_RESET);
    limparBuffer();
    getchar();
}

void cabecalho(const char *titulo) {
    printf("\n");
    printf(COR_ROSA "============================================================\n" COR_RESET);
    printf(COR_ROSA "  %s\n" COR_RESET, titulo);
    printf(COR_ROSA "============================================================\n" COR_RESET);
}

void linhaSeparadora(void) {
    printf(COR_ROSA "------------------------------------------------------------\n" COR_RESET);
}

int buscarAlunoPorId(int id) {
    int i;
    for (i = 0; i < totalAlunos; i++) {
        if (alunos[i].id == id) return i;
    }
    return -1;
}

int lerInteiroNoIntervalo(const char *msg, int min, int max) {
    int valor, ok;
    do {
        printf("%s", msg);
        ok = scanf("%d", &valor);
        limparBuffer();
        if (!ok || valor < min || valor > max) {
            printf(COR_VERMELHO "  [!] " COR_RESET
                   "Valor invalido. Digite entre %d e %d.\n", min, max);
            ok = 0;
        }
    } while (!ok);
    return valor;
}

void lerString(const char *msg, char *dest, int tamanho) {
    printf("%s", msg);
    fgets(dest, tamanho, stdin);
    dest[strcspn(dest, "\n")] = '\0';
}

/* ========== MENU ========== */

int menu(void) {
    int opcao;
    cabecalho("SISTEMA DE GERENCIAMENTO DE ACADEMIA");
    printf(COR_BRANCO "  1" COR_RESET " - Cadastrar aluno\n");
    printf(COR_BRANCO "  2" COR_RESET " - Listar alunos\n");
    printf(COR_BRANCO "  3" COR_RESET " - Pesquisar aluno\n");
    printf(COR_BRANCO "  4" COR_RESET " - Alterar status\n");
    printf(COR_BRANCO "  5" COR_RESET " - Trocar plano\n");
    printf(COR_BRANCO "  6" COR_RESET " - Registrar pagamento\n");
    printf(COR_BRANCO "  7" COR_RESET " - Listar pagamentos\n");
    printf(COR_BRANCO "  0" COR_RESET " - Sair\n");
    linhaSeparadora();
    opcao = lerInteiroNoIntervalo("  Opcao: ", 0, 7);
    return opcao;
}

/* ========== CADASTRAR ALUNO ========== */

void cadastrarAluno(void) {
    Aluno a;
    int i;

    cabecalho("CADASTRAR NOVO ALUNO");

    if (totalAlunos >= MAX_ALUNOS) {
        ERRO("Limite de alunos atingido.\n");
        pausar();
        return;
    }

    a.id     = proximoIdAluno++;
    a.status = 0;

    lerString("  Nome completo              : ", a.nome, MAX_NOME);
    if (strlen(a.nome) < 2) {
        ERRO("Nome muito curto. Cadastro cancelado.\n");
        pausar();
        return;
    }

    lerString("  E-mail                     : ", a.email, MAX_EMAIL);
    lerString("  Telefone                   : ", a.telefone, MAX_TELEFONE);
    lerString("  Data de matricula (DD/MM/AA): ", a.dataMatricula, MAX_DATA);

    printf("\n  Planos disponiveis:\n");
    for (i = 0; i < NUM_PLANOS; i++) {
        printf(COR_BRANCO "    %d" COR_RESET ". %s\n", i + 1, nomesPlanos[i]);
    }
    a.planoId = lerInteiroNoIntervalo("  Escolha o plano (1-4): ", 1, NUM_PLANOS);

    alunos[totalAlunos++] = a;

    printf(COR_VERDE "\n  [OK] " COR_RESET
           "Aluno cadastrado com sucesso! ID: %d\n", a.id);
    pausar();
}

/* ========== EXIBIR ALUNO ========== */

void exibirAluno(const Aluno *a) {
    const char *corStatus;
    if (a->status == 0)      corStatus = COR_VERDE;
    else if (a->status == 1) corStatus = COR_AMARELO;
    else                     corStatus = COR_VERMELHO;

    printf("  ID       : %d\n",  a->id);
    printf("  Nome     : %s\n",  a->nome);
    printf("  E-mail   : %s\n",  a->email);
    printf("  Telefone : %s\n",  a->telefone);
    printf("  Matricula: %s\n",  a->dataMatricula);
    printf("  Plano    : %s\n",  nomesPlanos[a->planoId - 1]);
    printf("  Status   : %s%s%s\n", corStatus, nomesStatus[a->status], COR_RESET);
}

/* ========== LISTAR ALUNOS ========== */

void listarAlunos(void) {
    int i;
    cabecalho("LISTA DE ALUNOS");

    if (totalAlunos == 0) {
        AVISO("Nenhum aluno cadastrado.\n");
        pausar();
        return;
    }

    printf("  %-4s %-30s %-15s %-14s %s\n",
           "ID", "Nome", "Telefone", "Plano", "Status");
    linhaSeparadora();

    for (i = 0; i < totalAlunos; i++) {
        char planoAbrev[20];
        const char *corStatus;
        sscanf(nomesPlanos[alunos[i].planoId - 1], "%19s", planoAbrev);

        if (alunos[i].status == 0)      corStatus = COR_VERDE;
        else if (alunos[i].status == 1) corStatus = COR_AMARELO;
        else                            corStatus = COR_VERMELHO;

        printf("  %-4d %-30s %-15s %-14s %s%s%s\n",
               alunos[i].id,
               alunos[i].nome,
               alunos[i].telefone,
               planoAbrev,
               corStatus, nomesStatus[alunos[i].status], COR_RESET);
    }

    printf(COR_ROSA "\n  Total: %d aluno(s)\n" COR_RESET, totalAlunos);
    pausar();
}

/* ========== PESQUISAR ALUNO ========== */

void pesquisarAluno(void) {
    char termo[MAX_NOME];
    char termoLower[MAX_NOME];
    int  i, encontrados = 0;

    cabecalho("PESQUISAR ALUNO");
    lerString("  Digite nome ou parte do nome: ", termo, MAX_NOME);

    if (strlen(termo) == 0) {
        ERRO("Termo vazio.\n");
        pausar();
        return;
    }

    strncpy(termoLower, termo, MAX_NOME - 1);
    termoLower[MAX_NOME - 1] = '\0';
    for (i = 0; termoLower[i]; i++) {
        if (termoLower[i] >= 'A' && termoLower[i] <= 'Z')
            termoLower[i] += 32;
    }

    for (i = 0; i < totalAlunos; i++) {
        char nomeLower[MAX_NOME];
        int  j;
        strncpy(nomeLower, alunos[i].nome, MAX_NOME - 1);
        nomeLower[MAX_NOME - 1] = '\0';
        for (j = 0; nomeLower[j]; j++) {
            if (nomeLower[j] >= 'A' && nomeLower[j] <= 'Z')
                nomeLower[j] += 32;
        }
        if (strstr(nomeLower, termoLower) != NULL) {
            linhaSeparadora();
            exibirAluno(&alunos[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        AVISO("Nenhum aluno encontrado com \"");
        printf("%s\".\n", termo);
    } else {
        printf(COR_VERDE "\n  %d resultado(s) encontrado(s).\n" COR_RESET, encontrados);
    }
    pausar();
}

/* ========== ALTERAR STATUS ========== */

void alterarStatus(void) {
    int id, idx, novoStatus;

    cabecalho("ALTERAR STATUS DO ALUNO");
    id  = lerInteiroNoIntervalo("  ID do aluno: ", 1, 99999);
    idx = buscarAlunoPorId(id);

    if (idx < 0) {
        printf(COR_VERMELHO "  [!] " COR_RESET
               "Aluno ID %d nao encontrado.\n", id);
        pausar();
        return;
    }

    exibirAluno(&alunos[idx]);

    printf("\n  Status disponiveis:\n");
    printf(COR_BRANCO "    0" COR_RESET ". " COR_VERDE  "Ativo\n"        COR_RESET);
    printf(COR_BRANCO "    1" COR_RESET ". " COR_AMARELO "Inativo\n"     COR_RESET);
    printf(COR_BRANCO "    2" COR_RESET ". " COR_VERMELHO "Inadimplente\n" COR_RESET);

    novoStatus = lerInteiroNoIntervalo("  Novo status (0-2): ", 0, 2);
    alunos[idx].status = novoStatus;

    printf(COR_VERDE "  [OK] " COR_RESET
           "Status atualizado para: %s\n", nomesStatus[novoStatus]);
    pausar();
}

/* ========== TROCAR PLANO ========== */

void trocarPlano(void) {
    int id, idx, novoPlano, i;

    cabecalho("TROCAR PLANO DO ALUNO");
    id  = lerInteiroNoIntervalo("  ID do aluno: ", 1, 99999);
    idx = buscarAlunoPorId(id);

    if (idx < 0) {
        printf(COR_VERMELHO "  [!] " COR_RESET
               "Aluno ID %d nao encontrado.\n", id);
        pausar();
        return;
    }

    exibirAluno(&alunos[idx]);

    printf("\n  Planos disponiveis:\n");
    for (i = 0; i < NUM_PLANOS; i++) {
        printf(COR_BRANCO "    %d" COR_RESET ". %s\n", i + 1, nomesPlanos[i]);
    }
    novoPlano = lerInteiroNoIntervalo("  Novo plano (1-4): ", 1, NUM_PLANOS);

    if (novoPlano == alunos[idx].planoId) {
        AVISO("O aluno ja esta neste plano.\n");
    } else {
        printf("  Plano anterior: %s\n", nomesPlanos[alunos[idx].planoId - 1]);
        alunos[idx].planoId = novoPlano;
        printf("  Plano atual   : %s\n", nomesPlanos[alunos[idx].planoId - 1]);
        printf(COR_VERDE "  [OK] " COR_RESET "Plano atualizado com sucesso!\n");
    }
    pausar();
}

/* ========== REGISTRAR PAGAMENTO ========== */

void registrarPagamento(void) {
    Pagamento p;
    int idx, i;

    cabecalho("REGISTRAR PAGAMENTO");

    if (totalPagamentos >= MAX_PAGAMENTOS) {
        ERRO("Limite de pagamentos atingido.\n");
        pausar();
        return;
    }

    p.alunoId = lerInteiroNoIntervalo("  ID do aluno: ", 1, 99999);
    idx = buscarAlunoPorId(p.alunoId);
    if (idx < 0) {
        ERRO("Aluno nao encontrado.\n");
        pausar();
        return;
    }

    printf("\n  Aluno       : " COR_BRANCO "%s\n" COR_RESET, alunos[idx].nome);
    printf("  Plano atual : %s\n", nomesPlanos[alunos[idx].planoId - 1]);
    printf("  Valor sugerido: " COR_AMARELO "R$ %.2f\n" COR_RESET,
           valoresPlanos[alunos[idx].planoId - 1]);

    printf("\n  Valor (0 = usar valor do plano): R$ ");
    scanf("%f", &p.valor);
    limparBuffer();
    if (p.valor <= 0.0f) {
        p.valor = valoresPlanos[alunos[idx].planoId - 1];
    }

    lerString("  Data (DD/MM/AAAA): ", p.data, MAX_DATA);

    printf("\n  Status do pagamento:\n");
    printf(COR_BRANCO "    0" COR_RESET ". " COR_VERDE   "Pago\n"     COR_RESET);
    printf(COR_BRANCO "    1" COR_RESET ". " COR_AMARELO "Pendente\n" COR_RESET);
    printf(COR_BRANCO "    2" COR_RESET ". " COR_VERMELHO "Atrasado\n" COR_RESET);
    p.status = lerInteiroNoIntervalo("  Status (0-2): ", 0, 2);

    if (p.status == 0) {
        printf("\n  Forma de pagamento:\n");
        for (i = 0; i < 4; i++) {
            printf(COR_BRANCO "    %d" COR_RESET ". %s\n", i, nomesForma[i]);
        }
        p.formaPagamento = lerInteiroNoIntervalo("  Forma (0-3): ", 0, 3);
    } else {
        p.formaPagamento = -1;
    }

    p.id = proximoIdPag++;

    if (p.status == 0 && alunos[idx].status == 2) {
        alunos[idx].status = 0;
        printf(COR_VERDE "  [OK] " COR_RESET
               "Status do aluno atualizado para Ativo.\n");
    }

    pagamentos[totalPagamentos++] = p;
    printf(COR_VERDE "  [OK] " COR_RESET
           "Pagamento registrado! ID: %d  Valor: R$ %.2f\n", p.id, p.valor);
    pausar();
}

/* ========== LISTAR PAGAMENTOS ========== */

void listarPagamentos(void) {
    int  i, filtroAluno, idx, exibidos;
    char usarFiltro;

    cabecalho("LISTAR PAGAMENTOS");

    if (totalPagamentos == 0) {
        AVISO("Nenhum pagamento registrado.\n");
        pausar();
        return;
    }

    printf("  Filtrar por aluno? (s/n): ");
    scanf(" %c", &usarFiltro);
    limparBuffer();

    filtroAluno = -1;
    if (usarFiltro == 's' || usarFiltro == 'S') {
        filtroAluno = lerInteiroNoIntervalo("  ID do aluno: ", 1, 99999);
        idx = buscarAlunoPorId(filtroAluno);
        if (idx < 0) {
            ERRO("Aluno nao encontrado.\n");
            pausar();
            return;
        }
        printf("  Pagamentos de: " COR_BRANCO "%s\n\n" COR_RESET, alunos[idx].nome);
    }

    printf("  %-4s %-6s %-10s %-12s %-10s %s\n",
           "ID", "Aluno", "Valor", "Data", "Status", "Forma");
    linhaSeparadora();

    exibidos = 0;
    for (i = 0; i < totalPagamentos; i++) {
        const char *corPag;
        const char *forma;

        if (filtroAluno != -1 && pagamentos[i].alunoId != filtroAluno) continue;

        if (pagamentos[i].status == 0)      corPag = COR_VERDE;
        else if (pagamentos[i].status == 1) corPag = COR_AMARELO;
        else                                corPag = COR_VERMELHO;

        forma = (pagamentos[i].formaPagamento >= 0)
                ? nomesForma[pagamentos[i].formaPagamento]
                : "-";

        printf("  %-4d %-6d R$%-8.2f %-12s %s%-10s%s %s\n",
               pagamentos[i].id,
               pagamentos[i].alunoId,
               pagamentos[i].valor,
               pagamentos[i].data,
               corPag, nomesPagStatus[pagamentos[i].status], COR_RESET,
               forma);
        exibidos++;
    }

    printf(COR_ROSA "\n  Total exibido: %d pagamento(s)\n" COR_RESET, exibidos);
    pausar();
}

/* ========== MAIN ========== */

int main(void) {
    int opcao;

    printf(COR_ROSA "\n  Bem-vindo ao Sistema de Gerenciamento da BIlLyGYm!\n" COR_RESET);

    do {
        opcao = menu();
        switch (opcao) {
            case 1: cadastrarAluno();     break;
            case 2: listarAlunos();       break;
            case 3: pesquisarAluno();     break;
            case 4: alterarStatus();      break;
            case 5: trocarPlano();        break;
            case 6: registrarPagamento(); break;
            case 7: listarPagamentos();   break;
            case 0:
                printf(COR_ROSA "\n  Encerrando o sistema. Ate logo!\n\n" COR_RESET);
                break;
            default:
                ERRO("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
