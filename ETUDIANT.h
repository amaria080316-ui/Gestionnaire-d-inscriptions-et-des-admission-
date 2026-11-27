#ifndef ETUDIANT_H
#define ETUDIANT_H
#include<string>
#include<map>
#include<vector>
#include"MATIERE.h"

class ETUDIANT{
private:
    std::string matricule_;
    std::string Nom_,Prenom_,Classe_;
    std::map<std::string,double>notes_;

public:
    ETUDIANT(const  std::string& matricule,std::string& Nom,std::string& Prenom,std::string& Classe);
    std::string getMatricule() const;
    std::string getNom() const;
    std::string getPrenom() const;
    std::string getClasse() const;
    bool aDesNotes() const;
    void Ajouternote(std::string& NomMatiere,double notes);
    double Moyenne(const std::vector<MATIERE>liste)const;

};

#endif // ETUDIANT_H
