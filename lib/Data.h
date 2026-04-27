/**
 * @file Data.h
 * @brief Definição das estruturas de dados principais e da classe estática Data.
 * * Este ficheiro agrupa as estruturas fundamentais (ficheiros/submissões, revisores, parâmetros e controlo) 
 * utilizadas em todo o programa, servindo como uma base de dados global em memória.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAXFLOW_PROJECT_DATA
#define MAXFLOW_PROJECT_DATA

#include <iostream>
#include <string>
#include <vector>

//Macros
#define ReviewerThemeDefault -1
#define FileThemeDafault -2
#define SuperNodeDefault -3

using std::string;
using std::vector;

/**
 * @brief Estrutura que representa um artigo/submissão (file).
 * * Armazena as informações cruciais de um ficheiro a ser revisto, como 
 * o ID único, título, autores e as suas áreas de domínio primário e secundário.
 */
struct file
{
  int id;
  string title;
  string authors;
  string email;
  int primary;
  int secondary;

  /**
   * @brief Operador de comparação para ordenação de submissões.
   * * Permite ordenar as submissões com base no seu identificador (id).
   * * @param f Referência para o objeto file a comparar.
   * @return true se o id atual for menor que o id do ficheiro f, false caso contrário.
   */
  bool operator<(const file& f) const {
    return this->id < f.id;
  }
};



/**
 * @brief Estrutura que representa um revisor (reviewer).
 * * Mantém o registo do ID único de um revisor, o seu nome e as 
 * suas áreas de especialidade primária e secundária.
 */
struct reviewer
{
  int id;
  string name;
  string email;
  int primary;
  int secondary;
};

/**
 * @brief Estrutura que guarda os parâmetros de restrição da conferência.
 * * Contém o número mínimo/máximo de revisões, assim como os identificadores 
 * globais para áreas de especialidade e domínios.
 */
struct parameters
{
  int minReviewsPerSubmission;
  int maxReviewsPerReviewer;
  int primaryReviewerExpertise;
  int secondaryReviewerExpertise;
  int primarySubmissionDomain;
  int secondarySubmissionDomain;
};

/**
 * @brief Estrutura responsável pelas opções de controlo do programa.
 * * Indica quais as funcionalidades ativas (como geração de assignments e análise de risco) 
 * e o nome do ficheiro de output a ser gerado.
 */
struct control
{
  int generateAssignments;
  int riskAnalysis;
  std::string outputFileName = "";
};

/**
 * @brief Classe global de acesso aos dados do projeto.
 * * Trata-se de uma classe estática utilizada para armazenar e aceder facilmente 
 * às listas de revisores, submissões e aos parâmetros/controlos em todo o projeto.
 */
class Data 
{
  public:
  static vector<reviewer> curReviewers;
  static vector<file> curFiles;
  static parameters curParameters;
  static control curControl;
  static std::vector<std::string> riskRes;
  static std::vector<std::vector<std::string>> riskResK;
};

#endif /* MAXFLOW_PROJECT_DATA */