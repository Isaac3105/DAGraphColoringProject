#ifndef GRAPH_COLORING_DA_BUILDER_H
#define GRAPH_COLORING_DA_BUILDER_H
#include "../lib/Graph.h"
#include "../lib/Data.h"
#include <string>
#include <map>
#include <vector>
#include <set>

using std::map;
using std::pair;
using std::string;
using std::to_string;
using std::vector;
using std::set;

class Builder
{
public:
    Builder(){}
    int graphBuilder();
    
    int webBuilder ();
    
    map<web, set<web>> edgeBuilder ();
};


#endif //GRAPH_COLORING_DA_BUILDER_H
