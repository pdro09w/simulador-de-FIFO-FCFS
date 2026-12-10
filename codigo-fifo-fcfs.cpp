#include <stdio.h>

#define MAX 100
typedef struct {
    int id, tempoChegada, duracao, prioridade, tempoRestante;
    int inicio, termino, retorno, espera, resposta;
} Processo;
typedef struct { int dados[MAX], inicio, fim; } Fila;

void inicializar(Fila *f) { f->inicio = f->fim = 0; }
void enfileirar(Fila *f, int indice) { f->dados[f->fim++] = indice; }
int desenfileirar(Fila *f) { return f->dados[f->inicio++]; }
int vazia(const Fila *f) { return f->inicio == f->fim; }

static void ordenar(Processo p[], int n) {
    for (int i = 1; i < n; i++) {
        Processo atual = p[i];
        int j = i - 1;
        while (j >= 0 && p[j].tempoChegada > atual.tempoChegada) {
            p[j+1] = p[j];
            j--;
        }
        p[j+1] = atual;
    }
}
void simular(Processo p[], int n) {
    Fila f;
    inicializar(&f);
	ordenar(p, n);
    int tempo = 0, proximo = 0, concluidos = 0;
    double se = 0, sr = 0, st = 0;
    printf("\nGantt: 0");
    while (concluidos < n) {
        if (vazia(&f) && proximo < n && tempo < p[proximo].tempoChegada) {
            tempo = p[proximo].tempoChegada;
            printf(" -- OCIOSO -- %d", tempo);
        }
        while (proximo < n && p[proximo].tempoChegada <= tempo)
            enfileirar(&f, proximo++);
        if (vazia(&f)) continue;
        Processo *a = &p[desenfileirar(&f)];
        a->inicio = tempo;
        tempo += a->duracao;
        a->tempoRestante = 0;
        a->termino = tempo;
        a->retorno = a->termino - a->tempoChegada;
        a->espera = a->retorno - a->duracao;
        a->resposta = a->inicio - a->tempoChegada;
        se += a->espera; sr += a->resposta; st += a->retorno;
        concluidos++;
        printf(" -- P%d -- %d", a->id, tempo);
    }
    printf("\nOrdem de execucao:");
    for (int i = 0; i < n; i++) printf(" P%d", p[i].id);
    printf("\n\nID Chegada CPU Inicio Termino Retorno Espera Resposta\n");
    for (int i = 0; i < n; i++)
        printf("P%d %7d %3d %6d %7d %7d %6d %8d\n", p[i].id,
            p[i].tempoChegada, p[i].duracao, p[i].inicio,
            p[i].termino, p[i].retorno, p[i].espera, p[i].resposta);
    printf("\nEspera media: %.2f\nRetorno medio: %.2f\n", se/n, st/n);
    printf("Resposta media: %.2f\nVazao: %.4f processos/unidade\n", sr/n, (double)n/tempo);
}

int main(void) {
    Processo p[MAX] = {0};
    int n;
    printf("Quantidade de processos (1 a %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        fprintf(stderr, "Quantidade invalida.\n"); return 1;
    }
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("P%d - chegada e duracao: ", p[i].id);
        if (scanf("%d %d", &p[i].tempoChegada, &p[i].duracao) != 2 ||
            p[i].tempoChegada < 0 || p[i].tempoChegada > 1000000 ||
            p[i].duracao < 1 || p[i].duracao > 1000000) {
            fprintf(stderr, "Entrada invalida.\n"); return 1;
        }
        p[i].tempoRestante = p[i].duracao;
    }
    simular(p, n);
    return 0;
}

