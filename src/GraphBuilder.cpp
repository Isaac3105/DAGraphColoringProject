//
// Created by greedisland on 3/16/26.
//

#include "GraphBuilder.h"
#include "../lib/Data.h"

int GraphBuilder::builder(Graph<string> *myGraph, map<file, vector<reviewer>> *linking)
{
    if (linking->empty())
    {
        return -1;
    }
    myGraph->addVertex("S");
    myGraph->addVertex("T");
    myGraph->findVertex("S")->setNum(SuperNodeDefault);
    myGraph->findVertex("S")->setLow(SuperNodeDefault);
    myGraph->findVertex("T")->setNum(SuperNodeDefault);
    myGraph->findVertex("T")->setLow(SuperNodeDefault);
    for (reviewer r : Data::curReviewers)
    {
        string key = to_string(r.id) + r.name;
        myGraph->addVertex(key);
        myGraph->findVertex(key)->setNum(r.primary);
        myGraph->findVertex(key)->setLow(r.secondary);
        myGraph->addEdge(key, "T", Data::curParameters.maxReviewsPerReviewer);

    }
    for (const file &f : Data::curFiles)
    {
        string key = to_string(f.id) + f.title;
        myGraph->addVertex(key);
        myGraph->findVertex(key)->setNum(f.primary);
        myGraph->findVertex(key)->setLow(f.secondary);
        myGraph->addEdge("S", key, Data::curParameters.minReviewsPerSubmission);
    }

    for (pair<file, vector<reviewer>> p : *linking)
    {
        for (const reviewer &r : p.second)
        {
            string rKey = to_string(r.id) + r.name;
            string fKey = to_string(p.first.id) + p.first.title;
            myGraph->addEdge(fKey, rKey, 1);
        }
    }
    return 0;
}