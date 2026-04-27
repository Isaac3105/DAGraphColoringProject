#include "Data.h"

vector<struct live_range> Data::listLiveRanges;
vector<struct web> Data::listWebs;
std::unordered_map<struct web, std::vector<struct web>> Data::listEdges;