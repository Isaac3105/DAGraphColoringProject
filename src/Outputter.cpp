#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "../lib/Data.h"
#include "Outputter.h"
#include "Runner.h"

using std::ofstream;

int Outputter::createFile(Graph<std::string>* g) {

    std::stringstream ss;
    ss << "#SubmissionId,ReviewerId,Match" << std::endl;
    for(auto v : g->getVertexSet()) {
        if (v->getLow() == ReviewerThemeDefault){ //variavel reviers bool
            for (const auto e : v->getIncoming()){
                if (e->getFlow() && std::stoi(e->getDest()->getInfo()) != 'S' && std::stoi(e->getDest()->getInfo()) != 'T'){
                    ss << std::stoi((e->getOrig())->getInfo()) << ", " << std::stoi(e->getDest()->getInfo()) << ", " << e->getDest()->getNum() << std::endl;
                }
            }
        }
    }
    int counter = 0;
    ss << "#ReviewerId,SubmissionId,Match" << std::endl;
    for(auto v : g->getVertexSet()) {
        if (v->getLow() == ReviewerThemeDefault){ //variavel reviers bool
            for (const auto e : v->getIncoming()){
                if (e->getFlow() && std::stoi(e->getDest()->getInfo()) != 's' && std::stoi(e->getDest()->getInfo()) != 't'){
                    counter++;
                    ss << std::stoi((e->getDest())->getInfo()) << ", " << std::stoi(e->getOrig()->getInfo()) << ", " << e->getDest()->getNum() << std::endl;
                }
            }
        }
    }

    ss <<  "#Total: " << counter << std::endl;
    
    if(!Runner::buildSuccess) {
        ss << "#SubmissionId,Domain,MissingReviews" << std::endl;
        const int minReviews = Data::curParameters.minReviewsPerSubmission;
        for(auto e : g->findVertex("S")->getAdj()) {
            int missing = e->getWeight() - e->getFlow();
            if (missing > 0){
                ss << std::stoi(e->getDest()->getInfo()) << ", " << e->getDest()->getNum() << ", " << missing << std::endl;
            }
        }
    } else if(Data::curControl.riskAnalysis > 0){
        ss << "#Risk Analysis: " << Data::curControl.riskAnalysis << std::endl;
        if (Data::curControl.riskAnalysis == 1){
            for (int i = 0; i < Data::riskRes.size(); i++){
                if (i == Data::riskRes.size() - 1) ss << std::stoi(Data::riskRes[i]);
                else ss << std::stoi(Data::riskRes[i]) << ", ";
            }
        } else if (Data::curControl.riskAnalysis > 1){
            for (int i = 0; i < Data::riskResK.size(); i++){
                for (int j = Data::riskResK[i].size()-1; j >= 0; j--){
                    if (j == 0) ss << std::stoi(Data::riskResK[i][j]);
                    else ss << std::stoi(Data::riskResK[i][j]) << ", ";
                }
                ss << std::endl;
            }
        }
        ss << std::endl;
    }
    ofstream f(Data::curControl.outputFileName);
    if (!f.is_open()) return -1;
    f << ss.str();
    f.close();
    return 0;
}

