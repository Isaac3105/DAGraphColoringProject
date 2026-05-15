#include "Data.h"

vector<struct live_range> Data::listLiveRanges;
vector<struct web> Data::listWebs;
std::map<struct web, std::set<struct web>> Data::listEdges;
int Data::numRegisters;
std::string Data::algorithmType;
Graph<int>* Data::g;
std::map<int, vector<web>> Data::dictLinha;
