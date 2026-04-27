#include "Runner.h"
#include <algorithm>
#include "../lib/Data.h"

bool Runner::buildSuccess = false;

Runner::Runner()
{
    this->g = new Graph<std::string>();
}

int Runner::run()
{

    return 1;
}


int Runner::mapper(std::map<file, vector<reviewer>> &m)
{
    if (Data::curControl.generateAssignments < 0 || Data::curControl.generateAssignments > 3)
    {
        return -1;
    }for(int i = 0; i < Data::curControl.riskAnalysis;i++){

        }
    for (file f : Data::curFiles)
    {
        vector<reviewer> cur = {};
        for (reviewer r : Data::curReviewers)
        {
            if (r.primary == f.primary)
            {
                cur.push_back(r);
            }
            if (Data::curControl.generateAssignments == 2 && r.primary == f.secondary)
            {
                cur.push_back(r);
            }
        }
        m[f] = cur;
    }
    return 0;
}