#ifndef MATIER_H
#define MATIERE_H
#include<string>

class MATIERE{
private:
    std::string NomMatieres;
    double Coefficients;

public:
    MATIERE(const std::string& NomMatieres,double Coefficients);
    std::string getNomMatieres() const;
    double getCoefficients() const;

};
#endif // MATIER_H
