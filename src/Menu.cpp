#include "Menu.h"

Menu::Menu(){
    this->parser = new Parser();
    this->builder = new GraphBuilder();
    this->runner = new Runner();
}

void Menu::run() const
{
    int action = -1;
    while (action == -1)
    {
        while (action < 1 || action > 8)
        {
            action = -1;
            std::cout << "1. Read file" << std::endl;
            std::cout << "2. Show submissions" << std::endl;
            std::cout << "3. Show reviewers" << std::endl;
            std::cout << "4. Show parameters" << std::endl;
            std::cout << "5. Show control" << std::endl;
            std::cout << "6. Build graph" << std::endl;
            std::cout << "7. Run Program" << std::endl;
            std::cout << "8. Show results" << std::endl;
            std::string temp;
            std::cin >> temp;
            try
            {
                action = std::stoi(temp);
            }
            catch(const std::exception& e)
            {
                action = -1;
            }
        }
        if(action == 1){
            readFileMenu();
        }
        else if(action == 2){
            showSumbissionsMenu();
        }
        else if(action == 3){
            showReviewersMenu();
        }
        else if(action == 4){
            showParametersMenu();
        }
        else if(action == 5){
            showControlMenu();
        }
        else if(action == 6){
            buildGraphMenu();
        }
        else if(action == 7){
            runProgramMenu();
        }
        else if(action == 8){
            showResultsMenu();
        }
        action = -1;
    }
}

void Menu::readFileMenu() const{
    std::cout << std::endl;

    std::cout << "Write input filename" << std::endl;
    std::string filename;
    std::cin >> filename;

    std::cout << "Reading..." << std::endl;

    Data::curControl = {};
    Data::curParameters = {};
    Data::curFiles = {};
    Data::curReviewers = {};
    runner->g = new Graph<std::string>();
    int retVal = parser->readFile(filename);
    if(retVal == 0){std::cout << "Read successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
    return;
}

void Menu::showSumbissionsMenu() const{
    std::cout << std::endl;
    for(file f: Data::curFiles){
        std::cout << f.id << " " << f.title << " " << f.authors << " " << f.email << " " << f.primary << " " << f.secondary << std::endl;
    }
    std::cout << std::endl;
}

void Menu::showReviewersMenu() const{
    std::cout << std::endl;
    for(reviewer r: Data::curReviewers){
        std::cout << r.id << " " << r.name << " " << r.email << " " << r.primary << " " << r.secondary << std::endl;
    }
    std::cout << std::endl;
}

void Menu::showParametersMenu() const{
    std::cout << std::endl;
    parameters p = Data::curParameters;
    std::cout << "MinReviewsPerSubmission: " << p.minReviewsPerSubmission << std::endl;
    std::cout << "MaxReviewsPerReviewer: " << p.maxReviewsPerReviewer << std::endl; 
    std::cout << "PrimaryReviewerExpertise: " << p.primaryReviewerExpertise << std::endl;
    std::cout << "SecondaryReviewerExpertise: " << p.secondaryReviewerExpertise << std::endl;
    std::cout << "PrimarySubmissionDomain: " << p.primarySubmissionDomain << std::endl;
    std::cout << "SecondarySubmissionDomain: " << p.secondarySubmissionDomain << std::endl;
    std::cout << std::endl;
}

void Menu::showControlMenu() const{
    std::cout << std::endl;
    control c = Data::curControl;
    std::cout << "GerenateAssigments: " << c.generateAssignments << std::endl;
    std::cout << "RiskAnalysis: " << c.riskAnalysis << std::endl; 
    std::cout << "OutputFileName: " << c.outputFileName << std::endl;
    std::cout << std::endl;
}

void Menu::buildGraphMenu() const{
    std::cout << std::endl;
    std::cout << "Building graph..." << std::endl;
    runner->g = new Graph<std::string>();
    std::map<file, vector<reviewer>> m;
    int retVal = runner->mapper(m);
    if(retVal == 0){std::cout << "Files and Reviewers Linked..." << std::endl;}
    else{std::cout << "Error" << std::endl; return;}

    retVal = builder->builder(runner->g, &m);
    if(retVal == 0){std::cout << "Build successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
}

void Menu::runProgramMenu() const{
    std::cout << std::endl;
    std::cout << "Running graph..." << std::endl;
    int retVal = runner->run();
    if(retVal == 0){std::cout << "Run successful" << std::endl;}
    else if (retVal == 1){std::cout << "Some submissions do not have the minimum reviews..." << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
}

void Menu::showResultsMenu() const{
    std::stringstream ss;
    ss << std::endl << std::endl;
    ss << "#SubmissionId,ReviewerId,Match" << std::endl;
    for(auto v : runner->g->getVertexSet()) {
        if (v->getLow() == ReviewerThemeDefault){ //variavel reviewers bool
            for (const auto e : v->getIncoming()){
                if (e->getFlow() && e->getDest()->getInfo()[0] != 'S' && e->getDest()->getInfo()[0] != 'T'){
                    ss << std::stoi((e->getOrig())->getInfo()) << ", " << std::stoi(e->getDest()->getInfo()) << ", " << e->getDest()->getNum() << std::endl;
                }
            }
        }
    }
    int counter = 0;
    ss << "#ReviewerId,SubmissionId,Match" << std::endl;
    for(auto v : runner->g->getVertexSet()) {
        if (v->getLow() == ReviewerThemeDefault){ //variavel reviewers bool
            for (const auto e : v->getIncoming()){
                if (e->getFlow() && e->getDest()->getInfo()[0] != 'S' && e->getDest()->getInfo()[0] != 'T'){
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
        for(auto e : runner->g->findVertex("S")->getAdj()) {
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
    std::cout << ss.str() << std::endl;
}

