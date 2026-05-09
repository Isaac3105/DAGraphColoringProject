/**
 * @file Graph.h
 * @brief Estruturas de dados e algoritmos essenciais para manipulação de grafos e fluxo máximo.
 * * Adaptação e implementação de algoritmos de Grafos como o Edmonds-Karp e DFS, 
 * utilizados primariamente para o emparelhamento entre revisores e artigos da conferência.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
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

#define INF std::numeric_limits<double>::max()

/************************* Vertex  **************************/

/**
 * @brief Representação genérica de um Vértice num Grafo.
 * * Encapsula a informação do nó assim como as suas arestas de saída e de entrada,
 * contendo ainda variáveis auxiliares necessárias para múltiplos algoritmos de travessia e fluxo.
 * * @tparam T Tipo de dados guardado no vértice.
 */
template <class T>
class Vertex {
public:
    Vertex(T in);
    bool operator<(Vertex<T> & vertex) const; // equired by MutablePriorityQueue

    T getInfo() const;
    std::vector<Edge<T> *> getAdj() const;
    bool isVisited() const;
    bool isProcessing() const;
    unsigned int getIndegree() const;
    double getDist() const;
    Edge<T> *getPath() const;
    std::vector<Edge<T> *> getIncoming() const;

    void setInfo(T info);
    void setVisited(bool visited);
    void setProcessing(bool processing);

    int getLow() const;
    void setLow(int value);
    int getNum() const;
    void setNum(int value);

    void setIndegree(unsigned int indegree);
    void setDist(double dist);
    void setPath(Edge<T> *path);

    /**
     * @brief Cria e adiciona uma aresta de saída deste vértice.
     * * @param dest Apontador para o vértice de destino.
     * @param w Peso / Capacidade da aresta criada.
     * @return Edge<T>* O apontador para a aresta recém-criada.
     */
    Edge<T> * addEdge(Vertex<T> *dest, double w);

    bool removeEdge(T in);
    void removeOutgoingEdges();

    //friend class MutablePriorityQueue<Vertex>;
protected:
    T info;                // info node
    std::vector<Edge<T> *> adj;  // outgoing edges

    // auxiliary fields
    bool visited = false; // used by DFS, BFS, Prim ...
    bool processing = false; // used by isDAG (in addition to the visited attribute)
    int low = -1, num = -1; // used by SCC Tarjan
    unsigned int indegree; // used by topsort
    double dist = 0;
    Edge<T> *path = nullptr;

    std::vector<Edge<T> *> incoming; // incoming edges

    int queueIndex = 0; 		// required by MutablePriorityQueue and UFDS

    void deleteEdge(Edge<T> *edge);
};

/********************** Edge  ****************************/

/**
 * @brief Representação genérica de uma Aresta num Grafo.
 * * Contém informações essenciais para algoritmos de fluxo em rede, tais como
 * capacidade (weight), fluxo atual e aresta reversa.
 * * @tparam T Tipo de dados guardado nos vértices ligados pela aresta.
 */
template <class T>
class Edge {
public:
    Edge(Vertex<T> *orig, Vertex<T> *dest, double w);

    Vertex<T> * getDest() const;
    double getWeight() const;
    bool isSelected() const;
    Vertex<T> * getOrig() const;
    Edge<T> *getReverse() const;
    double getFlow() const;

    void setSelected(bool selected);
    void setReverse(Edge<T> *reverse);
    void setFlow(double flow);
protected:
    Vertex<T> * dest; // destination vertex
    double weight; // edge weight, can also be used for capacity

    // auxiliary fields
    bool selected = false;

    // used for bidirectional edges
    Vertex<T> *orig;
    Edge<T> *reverse = nullptr;

    double flow; // for flow-related problems
};

/********************** Graph  ****************************/

/**
 * @brief Implementação de um Grafo Direcionado.
 * * Estrutura responsável por gerir a coleção de vértices e agilizar 
 * a manipulação geral do grafo construído no programa.
 * * @tparam T Tipo de dados a ser armazenado no grafo.
 */
template <class T>
class Graph {
public:
    ~Graph();
    bool addFilledVertex(Vertex<T> v);
    bool removeVertexIncomming(const T &in);
    /*
     * Auxiliary function to find a vertex with a given the content.
     */
    Vertex<T> *findVertex(const T &in) const;
    /*
     *  Adds a vertex with a given content or info (in) to a graph (this).
     *  Returns true if successful, and false if a vertex with that content already exists.
     */
    /**
     * @brief Adiciona um novo vértice ao grafo.
     * * @param in Conteúdo a guardar no novo vértice.
     * @return true se o vértice for inserido com sucesso, false se já existir.
     */
    bool addVertex(const T &in);
    bool removeVertex(const T &in);

    /*
     * Adds an edge to a graph (this), given the contents of the source and
     * destination vertices and the edge weight (w).
     * Returns true if successful, and false if the source or destination vertex does not exist.
     */
    /**
     * @brief Adiciona uma aresta ao grafo.
     * * @param sourc Conteúdo do vértice de origem.
     * @param dest Conteúdo do vértice de destino.
     * @param w Peso/Capacidade da aresta.
     * @return true se a aresta foi adicionada, false se a origem ou destino não existirem.
     */
    bool addEdge(const T &sourc, const T &dest, double w);
    bool removeEdge(const T &source, const T &dest);

    /**
     * @brief Adiciona uma aresta bidirecional entre dois vértices.
     * * Cria ambas as direções associando-as mutuamente no atributo 'reverse'.
     * * @param sourc Conteúdo do vértice de origem.
     * @param dest Conteúdo do vértice de destino.
     * @param w Capacidade partilhada por ambas as direções.
     * @return true em caso de sucesso, false caso contrário.
     */
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w);

    int getNumVertex() const;

    std::vector<Vertex<T> *> getVertexSet() const;

protected:
    std::vector<Vertex<T> *> vertexSet;    // vertex set

    double ** distMatrix = nullptr;   // dist matrix for Floyd-Warshall
    int **pathMatrix = nullptr;   // path matrix for Floyd-Warshall

    /*
     * Finds the index of the vertex with a given content.
     */
    int findVertexIdx(const T &in) const;
    /**
    * Auxiliary function to set the "path" field to make a spanning tree.
    */

};

void deleteMatrix(int **m, int n);
void deleteMatrix(double **m, int n);


/************************* Vertex  **************************/

template <class T>
Vertex<T>::Vertex(T in): info(in) {}
/*
 * Auxiliary function to add an outgoing edge to a vertex (this),
 * with a given destination vertex (d) and edge weight (w).
 */
template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double w) {
    auto newEdge = new Edge<T>(this, d, w);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

/*
 * Auxiliary function to remove an outgoing edge (with a given destination (d))
 * from a vertex (this).
 * Returns true if successful, and false if such edge does not exist.
 */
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
            removedEdge = true; // allows for multiple edges to connect the same pair of vertices (multigraph)
        }
        else {
            it++;
        }
    }
    return removedEdge;
}

/*
 * Auxiliary function to remove an outgoing edge of a vertex.
 */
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
    // Remove the corresponding edge from the incoming list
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

/********************** Edge  ****************************/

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

/********************** Graph  ****************************/

template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const {
    return vertexSet;
}

/*
 * Auxiliary function to find a vertex with a given content.
 */
template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->getInfo() == in)
            return v;
    return nullptr;
}

/*
 * Finds the index of the vertex with a given content.
 */
template <class T>
int Graph<T>::findVertexIdx(const T &in) const {
    for (unsigned i = 0; i < vertexSet.size(); i++)
        if (vertexSet[i]->getInfo() == in)
            return i;
    return -1;
}
/*
 *  Adds a vertex with a given content or info (in) to a graph (this).
 *  Returns true if successful, and false if a vertex with that content already exists.
 */
template <class T>
bool Graph<T>::addVertex(const T &in) {
    if (findVertex(in) != nullptr)
        return false;
    vertexSet.push_back(new Vertex<T>(in));
    return true;
}

/*
 *  Removes a vertex with a given content (in) from a graph (this), and
 *  all outgoing and incoming edges.
 *  Returns true if successful, and false if such vertex does not exist.
 */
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

/*
 * Adds an edge to a graph (this), given the contents of the source and
 * destination vertices and the edge weight (w).
 * Returns true if successful, and false if the source or destination vertex does not exist.
 */
template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, w);
    return true;
}

/*
 * Removes an edge from a graph (this).
 * The edge is identified by the source (sourc) and destination (dest) contents.
 * Returns true if successful, and false if such edge does not exist.
 */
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

// Function to test the given vertex 'w' and visit it if conditions are met
/**
 * @brief Testa um vértice e adiciona-o à fila BFS de pesquisa se for elegível.
 * * Usado pelo BFS (findAugmentingPath) para visitar nós não percorridos caso haja 
 * capacidade residual para passar fluxo.
 * @complexity O(1) de tempo e espaço.
 * * @param q Fila de processamento BFS.
 * @param e Aresta que chega ao vértice.
 * @param w Vértice destino sendo testado.
 * @param residual Capacidade residual calculada.
 */
template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    // Check if the vertex 'w' is not visited and there is residual capacity
    if (! w->isVisited() && residual > 0) {
        // Mark 'w' as visited, set the path through which it was reached, and enqueue it
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

/**
 * @brief Encontra um caminho de aumento num grafo de fluxo utilizando uma pesquisa BFS.
 * * Explora a rede de fluxos atual partindo do ponto inicial 's' e tentado chegar
 * a 't' procurando arestas com capacidade residual válida. 
 * @complexity O(V + E) onde V é o número de Vértices e E o número de Arestas do grafo.
 * * @param g Apontador para o grafo.
 * @param s Vértice de origem (source).
 * @param t Vértice de destino (target ou sink).
 * @return true se foi encontrado um caminho até ao target, false caso contrário.
 */
// Function to find an augmenting path using Breadth-First Search
template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t) {
    // Mark all vertices as not visited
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

    // Return true if a path to the target is found, false otherwise
    return t->isVisited();
}

/**
 * @brief Calcula a capacidade mínima residual ao longo de um caminho encontrado.
 * * Retraça o caminho a partir do target (t) pelo pointer guardado em getPath(), até
 * chegar à origem (s), para definir o gargalo limitador de fluxo.
 * @complexity O(V) no pior caso de tempo (tamanho do caminho).
 * * @param s Vértice de origem.
 * @param t Vértice de destino do qual se faz o backtracking do caminho.
 * @return double Valor numérico representando o fluxo máximo capaz de passar pelo caminho.
 */
// Function to find the minimum residual capacity along the augmenting path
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

    // Return the minimum residual capacity
    return f;
}

/**
 * @brief Atualiza a quantidade de fluxo nas arestas ao longo do caminho descoberto.
 * * Efetua a atualização somando fluxo às direções normais do caminho ou subtraindo 
 * caso atravesse arestas residuais invertidas.
 * @complexity O(V) no pior caso (tamanho do caminho).
 * * @param s Vértice de origem.
 * @param t Vértice de destino (sink).
 * @param f O valor de fluxo de aumento a aplicar no caminho.
 */
// Function to augment flow along the augmenting path with the given flow value
template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f) {
   
    Vertex<T>* tmp = t;

    while(tmp != s){
        if(tmp->getPath()->getOrig() == tmp){tmp->getPath()->setFlow(tmp->getPath()->getFlow()-f); tmp = tmp->getPath()->getDest();}
        else{tmp->getPath()->setFlow(tmp->getPath()->getFlow()+f); tmp = tmp->getPath()->getOrig();}
    }

}

/**
 * @brief Aplica o algoritmo de fluxo máximo Edmonds-Karp a um grafo.
 * * Determina o fluxo máximo que pode ser encaminhado no grafo partindo de source 
 * para target utilizando travessias contínuas BFS (caminhos mais curtos de augmentation).
 * Este algoritmo é a base da afetação das revisões no vosso projeto.
 * @complexity O(V * E^2) onde V é o número de vértices e E o número de arestas.
 * * @param g Apontador para o grafo alvo.
 * @param source Conteúdo que identifica o vértice "Source/Super Source".
 * @param target Conteúdo que identifica o vértice "Target/Super Target".
 */
// Main function implementing the Edmonds-Karp algorithm
template <class T>
void edmondsKarp(Graph<T> *g, T source, T target) {
    // Find source and target vertices in the graph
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