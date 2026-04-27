#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>
#include "../lib/Data.h"
#include "Parser.h"

using std::ifstream;

static std::string trim(const std::string &value) {
  size_t start = 0;
  size_t end = value.size();

  while (start < end && std::isspace(static_cast<unsigned char>(value[start]))) start++;
  while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) end--;

  return value.substr(start, end - start);
}

int Parser::readFile(string filename) {
  ifstream f(filename);
  if (!f.is_open()) {
    return -1;
  }

  string line = "initial";
  while (line != "#Submissions") getline(f, line);
  bool sub = false, rev = false, par = false, control = false;
  if (line == "#Submissions"){
    getline(f, line);
    while (getline(f, line)) {
      if(line == "#Reviewers") break;
      if(line.empty() || line[0] == '#') continue;
      
      std::stringstream ss(line);
      std::string field;
      file cur;
      int index = -1;
      while (std::getline(ss, field, ',')) {
        index++;
        std::string cleaned = trim(field);
        if (index == 0) cur.id = std::stoi(cleaned);
        if (index == 1) cur.title = cleaned;
        if (index == 2) cur.authors = cleaned;
        if (index == 3) cur.email = cleaned;
        if (index == 4) cur.primary = std::stoi(cleaned);
        if (index == 5 && !cleaned.empty()) cur.secondary = std::stoi(cleaned);
      }
      if (index == 4) cur.secondary = FileThemeDafault;
      if (index == 5 && trim(line).back() == ',') cur.secondary = FileThemeDafault;
      
      Data::curFiles.push_back(cur);
    }
  }

  if (line == "#Reviewers"){
    getline(f, line);
    while (getline(f, line)) {
      if(line == "#Parameters") break;
      if (line.empty() || line[0] == '#') continue;

      std::stringstream ss(line);
      std::string field;
      reviewer cur;
      int index = -1;
      while (std::getline(ss, field, ',')) {
        index++;
        std::string cleaned = trim(field);
        if (index == 0) cur.id = std::stoi(cleaned);
        if (index == 1) cur.name = cleaned;
        if (index == 2) cur.email = cleaned;
        if (index == 3) cur.primary = std::stoi(cleaned);
        if (index == 4) cur.secondary = ReviewerThemeDefault;
      }
      if (index == 3) cur.secondary = ReviewerThemeDefault;
      if (index == 4 && trim(line).back() == ',') cur.secondary = ReviewerThemeDefault;
      Data::curReviewers.push_back(cur);
    }
  }

  if (line == "#Parameters"){
    int index = 0;
    while (getline(f, line)) {
      if(line == "#Control") break;
      if(line.empty() || line[0] == '#') continue;

      std::stringstream ss(line);
      std::string field;
      
      std::getline(ss, field, ','); 
      std::getline(ss, field, ',');
      if (index == 0) Data::curParameters.minReviewsPerSubmission = std::stoi(field);
      if (index == 1) Data::curParameters.maxReviewsPerReviewer = std::stoi(field);
      if (index == 2) Data::curParameters.primaryReviewerExpertise = std::stoi(field);
      if (index == 3) Data::curParameters.secondaryReviewerExpertise = std::stoi(field);
      if (index == 4) Data::curParameters.primarySubmissionDomain = std::stoi(field);
      if (index == 5) Data::curParameters.secondarySubmissionDomain = std::stoi(field);
      index++;
    }
  }
  
  if (line == "#Control"){
    int index = 0;
    while (getline(f, line)) {
      if(line.empty() || line[0] == '#') continue;

      std::stringstream ss(line);
      std::string field;
      
      std::getline(ss, field, ','); 
      std::getline(ss, field, ',');
      if (index == 0) Data::curControl.generateAssignments = std::stoi(field);
      if (index == 1) Data::curControl.riskAnalysis = std::stoi(field);
      if (index == 2) Data::curControl.outputFileName = Data::curControl.outputFileName == "" ? field:Data::curControl.outputFileName;
      index++;
    }
  }
  f.close();
  return 0;
}

