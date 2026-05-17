/**
 * @file Graph.h
 * @brief Estruturas de dados e algoritmos genéricos para grafos orientados.
 * * Fornece vértices, arestas e operações de manipulação usadas no grafo de interferência
 * do projeto (webs como vértices, interferências como arestas). Inclui funções opcionais
 * de fluxo do módulo de AEAD (não utilizadas na alocação de registos deste projeto).
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef DA_TP_CLASSES_GRAPH
#define DA_TP_CLASSES_GRAPH

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <unordered_map>
#include "MutablePriorityQueue.h"
template <class T>
class Edge;

/** @brief Valor sentinela para capacidade residual infinita nos algoritmos de fluxo. */
#define INF std::numeric_limits<double>::max()

/************************* Vertex  **************************/

/**
 * @brief Vértice genérico de um grafo orientado.
 * * Armazena o identificador (info), adjacências e campos auxiliares para travessias,
 * coloração (num), simplificação (processing) e algoritmos de fluxo (flow, path).
 * @tparam T Tipo do conteúdo associado ao vértice (ex.: id da web).
 */
template <class T>
class Vertex {
public:
    /**
     * @brief Constrói um vértice com o conteúdo indicado.
     * @complexity O(1).
     * @param in Valor guardado em info.
     */
    Vertex(T in);

    /**
     * @brief Compara vértices pela distância (requerido por MutablePriorityQueue).
     * @complexity O(1).
     * @param vertex Vértice a comparar.
     * @return true se dist deste vértice for menor que a do outro.
     */
    bool operator<(Vertex<T> & vertex) const;

    /** @brief Devolve o conteúdo do vértice. @complexity O(1). @return Valor info. */
    T getInfo() const;
    /** @brief Devolve as arestas de saída. @complexity O(1). @return Lista de arestas adjacentes. */
    std::vector<Edge<T> *> getAdj() const;
    /** @brief Indica se o vértice foi visitado numa travessia. @complexity O(1). @return Estado visited. */
    bool isVisited() const;
    /** @brief Indica se o vértice está marcado como removido na simplificação. @complexity O(1). @return Estado processing. */
    bool isProcessing() const;
    /** @brief Devolve o indegree do vértice. @complexity O(1). @return Número de arestas de entrada. */
    unsigned int getIndegree() const;
    /** @brief Devolve a distância acumulada (ex.: Dijkstra). @complexity O(1). @return Valor dist. */
    double getDist() const;
    /** @brief Devolve a aresta predecessor no caminho atual. @complexity O(1). @return Ponteiro para aresta do caminho. */
    Edge<T> *getPath() const;
    /** @brief Devolve as arestas de entrada. @complexity O(1). @return Lista de arestas incoming. */
    std::vector<Edge<T> *> getIncoming() const;

    /** @brief Atualiza o conteúdo do vértice. @complexity O(1). @param info Novo valor. */
    void setInfo(T info);
    /** @brief Define o flag visited. @complexity O(1). @param visited Novo estado. */
    void setVisited(bool visited);
    /** @brief Define o flag processing (vértice removido na pilha de simplificação). @complexity O(1). @param processing Novo estado. */
    void setProcessing(bool processing);

    /** @brief Devolve o valor low (Tarjan SCC). @complexity O(1). @return Valor low. */
    int getLow() const;
    /** @brief Define o valor low. @complexity O(1). @param value Novo low. */
    void setLow(int value);
    /** @brief Devolve num (cor/registo atribuído, ou -1/-2 para estados especiais). @complexity O(1). @return Valor num. */
    int getNum() const;
    /** @brief Define num. @complexity O(1). @param value Novo num. */
    void setNum(int value);

    /** @brief Define o indegree. @complexity O(1). @param indegree Novo indegree. */
    void setIndegree(unsigned int indegree);
    /** @brief Define a distância. @complexity O(1). @param dist Novo dist. */
    void setDist(double dist);
    /** @brief Define a aresta predecessor. @complexity O(1). @param path Ponteiro para aresta. */
    void setPath(Edge<T> *path);

    /**
     * @brief Cria e adiciona uma aresta de saída para dest.
     * @complexity O(1) amortizado (push na lista de adjacência).
     * @param dest Vértice de destino.
     * @param w Peso/capacidade da aresta.
     * @return Ponteiro para a aresta criada.
     */
    Edge<T> * addEdge(Vertex<T> *dest, double w);

    /**
     * @brief Remove a aresta de saída cujo destino tem conteúdo in.
     * @complexity O(deg⁺), com deg⁺ o grau de saída deste vértice.
     * @param in Conteúdo do vértice destino.
     * @return true se alguma aresta foi removida.
     */
    bool removeEdge(T in);

    /**
     * @brief Remove todas as arestas de saída do vértice.
     * @complexity O(deg⁺).
     */
    void removeOutgoingEdges();

protected:
    T info;
    std::vector<Edge<T> *> adj;

    bool visited = false;
    bool processing = false;
    int low = -1, num = -1;
    unsigned int indegree;
    double dist = 0;
    Edge<T> *path = nullptr;

    std::vector<Edge<T> *> incoming;

    int queueIndex = 0;

    /**
     * @brief Remove uma aresta da lista de adjacência e atualiza incoming do destino.
     * @complexity O(deg⁺).
     * @param edge Aresta a eliminar.
     */
    void deleteEdge(Edge<T> *edge);
};

/********************** Edge  ****************************/

/**
 * @brief Aresta orientada entre dois vértices.
 * * Suporta peso/capacidade, fluxo e par reverso (campos usados pelas funções opcionais de fluxo em AEAD).
 * @tparam T Tipo do conteúdo dos vértices extremos.
 */
template <class T>
class Edge {
public:
    /**
     * @brief Constrói uma aresta de orig para dest.
     * @complexity O(1).
     * @param orig Vértice de origem.
     * @param dest Vértice de destino.
     * @param w Peso/capacidade.
     */
    Edge(Vertex<T> *orig, Vertex<T> *dest, double w);

    /** @brief Devolve o vértice destino. @complexity O(1). @return Ponteiro dest. */
    Vertex<T> * getDest() const;
    /** @brief Devolve o peso/capacidade. @complexity O(1). @return weight. */
    double getWeight() const;
    /** @brief Indica se a aresta está selecionada. @complexity O(1). @return Estado selected. */
    bool isSelected() const;
    /** @brief Devolve o vértice origem. @complexity O(1). @return Ponteiro orig. */
    Vertex<T> * getOrig() const;
    /** @brief Devolve a aresta reversa (grafos bidirecionais de fluxo). @complexity O(1). @return Ponteiro reverse. */
    Edge<T> *getReverse() const;
    /** @brief Devolve o fluxo atual na aresta. @complexity O(1). @return flow. */
    double getFlow() const;

    /** @brief Define selected. @complexity O(1). @param selected Novo estado. */
    void setSelected(bool selected);
    /** @brief Associa a aresta reversa. @complexity O(1). @param reverse Ponteiro para aresta inversa. */
    void setReverse(Edge<T> *reverse);
    /** @brief Define o fluxo. @complexity O(1). @param flow Novo fluxo. */
    void setFlow(double flow);
protected:
    Vertex<T> * dest;
    double weight;

    bool selected = false;

    Vertex<T> *orig;
    Edge<T> *reverse = nullptr;

    double flow;
};

/********************** Graph  ****************************/

/**
 * @brief Grafo orientado genérico armazenado em listas de adjacência.
 * * Usado como grafo de interferência: vértices = webs, arestas = interferências.
 * @tparam T Tipo do identificador de cada vértice.
 */
template <class T>
class Graph {
public:
    /**
     * @brief Destrutor: liberta vértices e matrizes auxiliares Floyd-Warshall.
     * @complexity O(V).
     */
    ~Graph();

    /**
     * @brief Adiciona um vértice já com o campo num preenchido.
     * @complexity O(V).
     * @param v Vértice modelo (usa-se apenas getInfo e getNum).
     * @return false se já existir vértice com o mesmo info.
     */
    bool addFilledVertex(Vertex<T> v);

    /**
     * @brief Remove um vértice e todas as arestas que lhe chegam (sem remover as de saída primeiro).
     * @complexity O(V · deḡ), com deḡ grau médio; O(E) no pior caso.
     * @param in Conteúdo do vértice a remover.
     * @return true se o vértice existia e foi removido.
     */
    bool removeVertexIncomming(const T &in);

    /**
     * @brief Procura um vértice pelo conteúdo.
     * @complexity O(V).
     * @param in Identificador procurado.
     * @return Ponteiro para o vértice, ou nullptr se não existir.
     */
    Vertex<T> *findVertex(const T &in) const;

    /**
     * @brief Adiciona um vértice com conteúdo in.
     * @complexity O(V).
     * @param in Conteúdo do novo vértice.
     * @return false se já existir vértice com o mesmo in.
     */
    bool addVertex(const T &in);

    /**
     * @brief Remove um vértice e todas as arestas incidentes.
     * @complexity O(E) no pior caso.
     * @param in Conteúdo do vértice a remover.
     * @return true se o vértice existia e foi removido.
     */
    bool removeVertex(const T &in);

    /**
     * @brief Adiciona uma aresta orientada sourc → dest.
     * @complexity O(V).
     * @param sourc Conteúdo do vértice origem.
     * @param dest Conteúdo do vértice destino.
     * @param w Peso da aresta.
     * @return false se origem ou destino não existirem.
     */
    bool addEdge(const T &sourc, const T &dest, double w);

    /**
     * @brief Remove a aresta orientada sourc → dest.
     * @complexity O(V).
     * @param source Conteúdo do vértice origem.
     * @param dest Conteúdo do vértice destino.
     * @return true se a aresta existia.
     */
    bool removeEdge(const T &source, const T &dest);

    /**
     * @brief Adiciona par de arestas opostas com capacidade w e ligação reverse.
     * @complexity O(V).
     * @param sourc Conteúdo do vértice origem.
     * @param dest Conteúdo do vértice destino.
     * @param w Capacidade partilhada.
     * @return false se algum vértice não existir.
     */
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w);

    /**
     * @brief Devolve o número de vértices.
     * @complexity O(1).
     * @return |V|.
     */
    int getNumVertex() const;

    /**
     * @brief Devolve o conjunto de vértices.
     * @complexity O(1).
     * @return Cópia do vetor de ponteiros para vértices.
     */
    std::vector<Vertex<T> *> getVertexSet() const;

protected:
    std::vector<Vertex<T> *> vertexSet;

    double ** distMatrix = nullptr;
    int **pathMatrix = nullptr;

    /**
     * @brief Índice do vértice com conteúdo in no vertexSet.
     * @complexity O(V).
     * @param in Conteúdo procurado.
     * @return Índice, ou -1 se não existir.
     */
    int findVertexIdx(const T &in) const;

};

/**
 * @brief Liberta uma matriz quadrada de inteiros n×n.
 * @complexity O(n²).
 * @param m Matriz a libertar.
 * @param n Dimensão.
 */
void deleteMatrix(int **m, int n);

/**
 * @brief Liberta uma matriz quadrada de doubles n×n.
 * @complexity O(n²).
 * @param m Matriz a libertar.
 * @param n Dimensão.
 */
void deleteMatrix(double **m, int n);

/**
 * @brief Cria uma cópia profunda do grafo por valor.
 * * Duplica vértices, arestas, flags auxiliares e ligações reverse/path.
 * @complexity O(E).
 * @param sourceGraph Grafo de origem.
 * @return Novo grafo independente.
 */
template <class T>
Graph<T> copyGraphByValue(const Graph<T> &sourceGraph);

/**
 * @brief Expande um vértice na BFS de fluxo se houver capacidade residual.
 * @complexity O(1).
 * @param q Fila BFS.
 * @param e Aresta que chega a w.
 * @param w Vértice candidato.
 * @param residual Capacidade residual em e.
 */
template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual);

/**
 * @brief Procura um caminho de aumento (BFS) num grafo de fluxo.
 * @complexity O(E).
 * @param g Grafo de fluxo.
 * @param s Vértice fonte.
 * @param t Vértice destino.
 * @return true se t for alcançável a partir de s com capacidade residual.
 */
template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t);

/**
 * @brief Calcula o mínimo residual ao longo do caminho s→t definido por getPath().
 * @complexity O(V).
 * @param s Fonte.
 * @param t Destino.
 * @return Fluxo máximo admissível no caminho (gargalo).
 */
template <class T>
double findMinResidualAlongPath(Vertex<T> *s, Vertex<T> *t);

/**
 * @brief Aumenta o fluxo ao longo do caminho atual em f unidades.
 * @complexity O(V).
 * @param s Fonte.
 * @param t Destino.
 * @param f Fluxo a adicionar.
 */
template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f);

/**
 * @brief Edmonds-Karp (opcional, módulo AEAD; não usado na alocação de registos).
 * @complexity O(V · E²).
 * @param g Grafo de fluxo.
 * @param source Identificador da fonte.
 * @param target Identificador do sumidouro.
 */
template <class T>
void edmondsKarp(Graph<T> *g, T source, T target);

/************************* Implementações (templates) **************************/

template <class T>
Vertex<T>::Vertex(T in): info(in) {}

template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double w) {
    auto newEdge = new Edge<T>(this, d, w);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

template <class T>
bool Vertex<T>::removeEdge(T in) {
    bool removedEdge = false;
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        Vertex<T> *dest = edge->getDest();
        if (dest->getInfo() == in) {
            it = adj.erase(it);
            deleteEdge(edge);
            removedEdge = true;
        }
        else {
            it++;
        }
    }
    return removedEdge;
}

template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}

template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->dist < vertex.dist;
}

template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

template <class T>
int Vertex<T>::getLow() const {
    return this->low;
}

template <class T>
void Vertex<T>::setLow(int value) {
    this->low = value;
}

template <class T>
int Vertex<T>::getNum() const {
    return this->num;
}

template <class T>
void Vertex<T>::setNum(int value) {
    this->num = value;
}

template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}

template <class T>
bool Vertex<T>::isVisited() const {
    return this->visited;
}

template <class T>
bool Vertex<T>::isProcessing() const {
    return this->processing;
}

template <class T>
unsigned int Vertex<T>::getIndegree() const {
    return this->indegree;
}

template <class T>
double Vertex<T>::getDist() const {
    return this->dist;
}

template <class T>
Edge<T> *Vertex<T>::getPath() const {
    return this->path;
}

template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const {
    return this->incoming;
}

template <class T>
void Vertex<T>::setInfo(T in) {
    this->info = in;
}

template <class T>
void Vertex<T>::setVisited(bool visited) {
    this->visited = visited;
}

template <class T>
void Vertex<T>::setProcessing(bool processing) {
    this->processing = processing;
}

template <class T>
void Vertex<T>::setIndegree(unsigned int indegree) {
    this->indegree = indegree;
}

template <class T>
void Vertex<T>::setDist(double dist) {
    this->dist = dist;
}

template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    this->path = path;
}

template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge) {
    Vertex<T> *dest = edge->getDest();
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end()) {
        if ((*it)->getOrig()->getInfo() == info) {
            it = dest->incoming.erase(it);
        }
        else {
            it++;
        }
    }
    delete edge;
}

template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double w): orig(orig), dest(dest), weight(w) {}

template <class T>
Vertex<T> * Edge<T>::getDest() const {
    return this->dest;
}

template <class T>
double Edge<T>::getWeight() const {
    return this->weight;
}

template <class T>
Vertex<T> * Edge<T>::getOrig() const {
    return this->orig;
}

template <class T>
Edge<T> *Edge<T>::getReverse() const {
    return this->reverse;
}

template <class T>
bool Edge<T>::isSelected() const {
    return this->selected;
}

template <class T>
double Edge<T>::getFlow() const {
    return flow;
}

template <class T>
void Edge<T>::setSelected(bool selected) {
    this->selected = selected;
}

template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) {
    this->reverse = reverse;
}

template <class T>
void Edge<T>::setFlow(double flow) {
    this->flow = flow;
}

template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const {
    return vertexSet;
}

template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->getInfo() == in)
            return v;
    return nullptr;
}

template <class T>
int Graph<T>::findVertexIdx(const T &in) const {
    for (unsigned i = 0; i < vertexSet.size(); i++)
        if (vertexSet[i]->getInfo() == in)
            return i;
    return -1;
}

template <class T>
bool Graph<T>::addVertex(const T &in) {
    if (findVertex(in) != nullptr)
        return false;
    vertexSet.push_back(new Vertex<T>(in));
    return true;
}

template <class T>
bool Graph<T>::removeVertex(const T &in) {
    for (auto it = vertexSet.begin(); it != vertexSet.end(); it++) {
        if ((*it)->getInfo() == in) {
            auto v = *it;
            v->removeOutgoingEdges();
            for (auto u : vertexSet) {
                u->removeEdge(v->getInfo());
            }
            vertexSet.erase(it);
            delete v;
            return true;
        }
    }
    return false;
}

template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, w);
    return true;
}

template <class T>
bool Graph<T>::removeEdge(const T &sourc, const T &dest) {
    Vertex<T> * srcVertex = findVertex(sourc);
    if (srcVertex == nullptr) {
        return false;
    }
    return srcVertex->removeEdge(dest);
}

template <class T>
bool Graph<T>::addBidirectionalEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e1 = v1->addEdge(v2, w);
    auto e2 = v2->addEdge(v1, w);
    e1->setReverse(e2);
    e2->setReverse(e1);
    return true;
}

inline void deleteMatrix(int **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

inline void deleteMatrix(double **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

template <class T>
Graph<T>::~Graph() {
    deleteMatrix(distMatrix, vertexSet.size());
    deleteMatrix(pathMatrix, vertexSet.size());
}

template <class T>
Graph<T> copyGraphByValue(const Graph<T> &sourceGraph) {
    Graph<T> copiedGraph;

    std::unordered_map<Vertex<T> *, Vertex<T> *> vertexMap;
    std::unordered_map<Edge<T> *, Edge<T> *> edgeMap;

    std::vector<Vertex<T> *> sourceVertices = sourceGraph.getVertexSet();
    vertexMap.reserve(sourceVertices.size());

    for (Vertex<T> *oldVertex : sourceVertices) {
        copiedGraph.addVertex(oldVertex->getInfo());
        Vertex<T> *newVertex = copiedGraph.findVertex(oldVertex->getInfo());

        newVertex->setVisited(oldVertex->isVisited());
        newVertex->setProcessing(oldVertex->isProcessing());
        newVertex->setLow(oldVertex->getLow());
        newVertex->setNum(oldVertex->getNum());
        newVertex->setIndegree(oldVertex->getIndegree());
        newVertex->setDist(oldVertex->getDist());

        vertexMap[oldVertex] = newVertex;
    }

    for (Vertex<T> *oldVertex : sourceVertices) {
        Vertex<T> *newOrig = vertexMap[oldVertex];
        for (Edge<T> *oldEdge : oldVertex->getAdj()) {
            Vertex<T> *newDest = vertexMap[oldEdge->getDest()];
            Edge<T> *newEdge = newOrig->addEdge(newDest, oldEdge->getWeight());
            newEdge->setSelected(oldEdge->isSelected());
            newEdge->setFlow(oldEdge->getFlow());
            edgeMap[oldEdge] = newEdge;
        }
    }

    for (Vertex<T> *oldVertex : sourceVertices) {
        for (Edge<T> *oldEdge : oldVertex->getAdj()) {
            Edge<T> *oldReverse = oldEdge->getReverse();
            if (oldReverse != nullptr) {
                edgeMap[oldEdge]->setReverse(edgeMap[oldReverse]);
            }
        }
    }

    for (Vertex<T> *oldVertex : sourceVertices) {
        Edge<T> *oldPath = oldVertex->getPath();
        if (oldPath != nullptr) {
            Vertex<T> *newVertex = vertexMap[oldVertex];
            Edge<T> *newPath = edgeMap[oldPath];
            newVertex->setPath(newPath);
        }
    }

    return copiedGraph;
}

template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    if (! w->isVisited() && residual > 0) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t) {
    for(Vertex<T>* v : g->getVertexSet()) {
        v->setVisited(false);
        v->setPath(nullptr);
    }

    std::queue<Vertex<T>*> q;

    q.push(s);
    
    while(!q.empty()){
        Vertex<T>* v = q.front();
        q.pop();
        for(Edge<T>* e : v->getAdj()){
            testAndVisit(q,e,e->getDest(),e->getWeight() - e->getFlow());
        }
        for(Edge<T>* e : v->getIncoming()){
            testAndVisit(q,e,e->getOrig(),e->getFlow());
        }
        if(t->isVisited()){break;}
    }

    return t->isVisited();
}

template <class T>
double findMinResidualAlongPath(Vertex<T> *s, Vertex<T> *t) {
    double f = INF;

    Vertex<T>* tmp = t;

    while(tmp != s){
        double residual = 0.0;
        if(tmp->getPath()->getOrig() == tmp){residual = tmp->getPath()->getFlow(); tmp = tmp->getPath()->getDest();}
        else{residual = tmp->getPath()->getWeight() - tmp->getPath()->getFlow(); tmp = tmp->getPath()->getOrig();}
        if(residual < f){f = residual;}
    }

    return f;
}

template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f) {
   
    Vertex<T>* tmp = t;

    while(tmp != s){
        if(tmp->getPath()->getOrig() == tmp){tmp->getPath()->setFlow(tmp->getPath()->getFlow()-f); tmp = tmp->getPath()->getDest();}
        else{tmp->getPath()->setFlow(tmp->getPath()->getFlow()+f); tmp = tmp->getPath()->getOrig();}
    }

}

template <class T>
void edmondsKarp(Graph<T> *g, T source, T target) {
    Vertex<T>* s = g->findVertex(source);
    Vertex<T>* t = g->findVertex(target);

    for(Vertex<T>* v : g->getVertexSet()){
        for(Edge<T>* e : v->getAdj()){
            e->setFlow(0.0);
        }
    }

    while(findAugmentingPath(g,s,t)){
        double flow = findMinResidualAlongPath(s,t);
        augmentFlowAlongPath(s,t,flow);
    }
}

template <class T>
bool Graph<T>::addFilledVertex(Vertex<T> v) {
    if (findVertex(v.getInfo()) != nullptr)
        return false;
    Vertex<T>* newVertex = new Vertex<T>(v.getInfo());
    newVertex->setNum(v.getNum());
    vertexSet.push_back(newVertex);
    return true;
}

template <class T>
bool Graph<T>::removeVertexIncomming(const T &in) {
    for (auto it = vertexSet.begin(); it != vertexSet.end(); it++) {
        if ((*it)->getInfo() == in) {
            auto v = *it;
            for (auto u : vertexSet) {
                u->removeEdge(v->getInfo());
            }
            vertexSet.erase(it);
            delete v;
            return true;
        }
    }
    return false;
}

#endif /* DA_TP_CLASSES_GRAPH */
