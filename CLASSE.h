#ifndef CLASSE_H
#define CLASSE_H
#include "ETUDIANT.h"
#include "MATIERE.h"
#include<string>
#include<vector>

class CLASSE{
private:
    std::string nom;
    std::vector<ETUDIANT>etudiant_;

public:
    CLASSE(const std::string& nom);
    std::string& getNom();
    void ajouterEtudiant(const ETUDIANT& etudiant);
    double MoyenneClasse(const std::vector<MATIERE>& matieres) const;

    // Liste des étudiants triée du meilleur au moins bon
    std::vector<ETUDIANT> Classement(const std::vector<MATIERE>& matieres) const;
};


#endif // CLASSE_H
