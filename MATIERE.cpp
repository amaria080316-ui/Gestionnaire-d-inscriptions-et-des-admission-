#include"MATIERE.h"
#include"EXEPTION.h"

MATIERE::MATIERE(const std::string& NomMatieres,double Coefficients):NomMatieres_(NomMatieres),Coefficients_(Coefficients){
    if(Coefficients<=0){
        throw CoefficientsInvalideException();
    }
}

std::string MATIERE::getNomMatieres() const{
    return NomMatieres_;
}

double MATIERE::getNomCoefficients() const{
    return Coefficients_;
}
