/**
 * @file UFDS.h
 * @brief Implementação de Union-Find Disjoint Set (UFDS) com path compression e union by rank.
 * * Utilizada na construção de webs para fundir live ranges da mesma variável que se sobrepõem
 * nas mesmas linhas de programa.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef DA_TP_CLASSES_UFDS
#define DA_TP_CLASSES_UFDS

#include <vector>
#include <map>

/**
 * @brief Estrutura Union-Find para agrupar conjuntos disjuntos de live ranges.
 * * Mantém um floresta de árvores onde cada nó aponta para o seu representante (path)
 * e o rank limita a altura das árvores na união.
 */
class UFDS {
public:
    /**
     * @brief Constrói uma estrutura UFDS com N conjuntos singleton.
     * * Inicializa path[i]=i e rank[i]=0 para todos os elementos.
     * @complexity O(n) — n é o número de elementos.
     * @param N Número de elementos (live ranges da mesma variável).
     */
    UFDS(unsigned int N);

    /**
     * @brief Devolve o representante (raiz) do conjunto que contém o elemento i.
     * * Aplica path compression durante a descida recursiva.
     * @complexity Quase O(1) por chamada — muito rápido na prática.
     * @param i Índice do elemento.
     * @return Índice do representante do conjunto.
     */
    unsigned long findSet(unsigned int i);

    /**
     * @brief Verifica se dois elementos pertencem ao mesmo conjunto.
     * @complexity Quase O(1) por chamada.
     * @param i Primeiro elemento.
     * @param j Segundo elemento.
     * @return true se i e j estão no mesmo conjunto, false caso contrário.
     */
    bool isSameSet(unsigned int i, unsigned int j);

    /**
     * @brief Une os conjuntos que contêm i e j (union by rank).
     * * Não faz nada se i e j já estiverem no mesmo conjunto.
     * @complexity Quase O(1) por chamada.
     * @param i Primeiro elemento.
     * @param j Segundo elemento.
     */
    void linkSets(unsigned int i, unsigned int j);

    /**
     * @brief Expande a estrutura UFDS numa lista de conjuntos disjuntos.
     * * Cada vetor interno contém os ids dos live ranges pertencentes à mesma componente.
     * @complexity O(n) — n é o número de elementos.
     * @return Vetor de conjuntos, cada um com os índices dos elementos agrupados.
     */
    std::vector<std::vector<int>> unpack();
private:
    /** @brief Pai de cada nó na floresta (path[i] pode ser i se i for raiz). */
    std::vector<unsigned int> path;
    /** @brief Rank (cota superior da altura) da árvore cuja raiz é i. */
    std::vector<unsigned int> rank;
};


#endif //DA_TP_CLASSES_UFDS
