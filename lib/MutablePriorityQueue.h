/**
 * @file MutablePriorityQueue.h
 * @brief Fila de prioridade mutável implementada como min-heap binário.
 * * Permite inserção, extração do mínimo e decrease-key em O(log n); requer que T tenha
 * campo queueIndex e operador< definido. Incluída como utilitário genérico do curso de DA.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef DA_TP_CLASSES_MUTABLEPRIORITYQUEUE
#define DA_TP_CLASSES_MUTABLEPRIORITYQUEUE

#include <vector>

/**
 * @brief Fila de prioridade com atualização de chaves (decrease-key).
 * @tparam T Tipo dos elementos; deve expor int queueIndex e operator<.
 */
template <class T>
class MutablePriorityQueue {
    std::vector<T *> H;
    void heapifyUp(unsigned i);
    void heapifyDown(unsigned i);
    inline void set(unsigned i, T * x);
public:
    /**
     * @brief Constrói uma fila vazia (índice 0 reservado para facilitar cálculos pai/filho).
     * @complexity O(1) — tempo constante.
     */
    MutablePriorityQueue();

    /**
     * @brief Insere um elemento na fila e reordena o heap.
     * @complexity O(log n) — n é o número de elementos na fila.
     * @param x Ponteiro para o elemento a inserir.
     */
    void insert(T * x);

    /**
     * @brief Remove e devolve o elemento de menor prioridade.
     * @complexity O(log n) — n é o número de elementos na fila.
     * @return Ponteiro para o mínimo; queueIndex do elemento fica a 0.
     */
    T * extractMin();

    /**
     * @brief Diminui a chave de um elemento já presente na fila.
     * @complexity O(log n) — n é o número de elementos na fila.
     * @param x Ponteiro para o elemento cuja prioridade diminuiu.
     */
    void decreaseKey(T * x);

    /**
     * @brief Indica se a fila está vazia.
     * @complexity O(1) — tempo constante.
     * @return true se não existirem elementos (além do sentinela), false caso contrário.
     */
    bool empty();
};

// Index calculations
#define parent(i) ((i) / 2)
#define leftChild(i) ((i) * 2)

template <class T>
MutablePriorityQueue<T>::MutablePriorityQueue() {
    H.push_back(nullptr);
    // indices will be used starting in 1
    // to facilitate parent/child calculations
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
            ++k; // right child of i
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
