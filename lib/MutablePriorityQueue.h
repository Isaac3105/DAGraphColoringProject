/**
 * @file MutablePriorityQueue.h
 * @brief Fila de prioridade mutável implementada como min-heap binário.
 * * Permite inserção, extração do mínimo e decrease-key em tempo logarítmico.
 * Utilitário genérico do curso de Algoritmos e Estruturas de Dados (ex.: Dijkstra).
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef DA_TP_CLASSES_MUTABLEPRIORITYQUEUE
#define DA_TP_CLASSES_MUTABLEPRIORITYQUEUE

#include <vector>

/**
 * @brief Fila de prioridade com atualização de chaves (decrease-key).
 * * Os índices do heap começam em 1 (posição 0 reservada) para simplificar os macros
 * parent/leftChild. O elemento de menor prioridade está sempre na raiz H[1].
 * @tparam T Tipo armazenado na fila; deve expor int queueIndex e operator&lt; (min-heap).
 */
template <class T>
class MutablePriorityQueue {
    /** @brief Heap binário de ponteiros; H[0] é sentinela nula. */
    std::vector<T *> H;

    /**
     * @brief Restaura a propriedade de heap subindo um elemento.
     * @complexity O(log n).
     * @param i Índice do nó a subir.
     */
    void heapifyUp(unsigned i);

    /**
     * @brief Restaura a propriedade de heap descendo um elemento.
     * @complexity O(log n).
     * @param i Índice do nó a descer.
     */
    void heapifyDown(unsigned i);

    /**
     * @brief Coloca x na posição i e atualiza queueIndex.
     * @complexity O(1).
     * @param i Posição no heap.
     * @param x Elemento a guardar.
     */
    inline void set(unsigned i, T * x);

public:
    /**
     * @brief Constrói uma fila vazia.
     * * Insere nullptr em H[0] para que os índices úteis comecem em 1.
     * @complexity O(1).
     */
    MutablePriorityQueue();

    /**
     * @brief Insere um elemento e reordena o heap.
     * @complexity O(log n), com n = |H| − 1.
     * @param x Ponteiro para o elemento a inserir.
     */
    void insert(T * x);

    /**
     * @brief Remove e devolve o elemento de menor prioridade.
     * @complexity O(log n).
     * @return Ponteiro para o mínimo; queueIndex do elemento passa a 0.
     */
    T * extractMin();

    /**
     * @brief Diminui a chave de um elemento já presente na fila.
     * * Assume que x->queueIndex aponta para a posição atual no heap.
     * @complexity O(log n).
     * @param x Ponteiro para o elemento cuja prioridade diminuiu.
     */
    void decreaseKey(T * x);

    /**
     * @brief Indica se a fila está vazia.
     * @complexity O(1).
     * @return true se só existir o sentinela em H[0], false caso contrário.
     */
    bool empty();
};

/** @brief Índice do pai do nó i no heap (indexação a partir de 1). */
#define parent(i) ((i) / 2)
/** @brief Índice do filho esquerdo do nó i no heap. */
#define leftChild(i) ((i) * 2)

template <class T>
MutablePriorityQueue<T>::MutablePriorityQueue() {
    H.push_back(nullptr);
}

template <class T>
bool MutablePriorityQueue<T>::empty() {
    return H.size() == 1;
}

template <class T>
T* MutablePriorityQueue<T>::extractMin() {
    auto x = H[1];
    H[1] = H.back();
    H.pop_back();
    if(H.size() > 1) heapifyDown(1);
    x->queueIndex = 0;
    return x;
}

template <class T>
void MutablePriorityQueue<T>::insert(T *x) {
    H.push_back(x);
    heapifyUp(H.size()-1);
}

template <class T>
void MutablePriorityQueue<T>::decreaseKey(T *x) {
    heapifyUp(x->queueIndex);
}

template <class T>
void MutablePriorityQueue<T>::heapifyUp(unsigned i) {
    auto x = H[i];
    while (i > 1 && *x < *H[parent(i)]) {
        set(i, H[parent(i)]);
        i = parent(i);
    }
    set(i, x);
}

template <class T>
void MutablePriorityQueue<T>::heapifyDown(unsigned i) {
    auto x = H[i];
    while (true) {
        unsigned k = leftChild(i);
        if (k >= H.size())
            break;
        if (k+1 < H.size() && *H[k+1] < *H[k])
            ++k;
        if ( ! (*H[k] < *x) )
            break;
        set(i, H[k]);
        i = k;
    }
    set(i, x);
}

template <class T>
void MutablePriorityQueue<T>::set(unsigned i, T * x) {
    H[i] = x;
    x->queueIndex = i;
}

#endif /* DA_TP_CLASSES_MUTABLEPRIORITYQUEUE */
