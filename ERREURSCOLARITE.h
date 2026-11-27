
#ifndef ERREURSCOLARITE_H
#define ERREURSCOLARITE_H

#include <stdexcept>
#include <string>

class ERREURSCOLARITE : public std::runtime_error {
public:
    ERREURSCOLARITE(const std::string& message);
};

class NoteInvalideException : public ErreurScolarite {
public:
    NoteInvalideException();
};

class CoefficientInvalideException : public ErreurScolarite {
public:
    CoefficientInvalideException();
};

class EtudiantIntrouvableException : public ErreurScolarite {
public:
    EtudiantIntrouvableException(const std::string& matricule);
};

class MatiereIntrouvableException : public ErreurScolarite {
public:
    MatiereIntrouvableException(const std::string& NomMatieres_);
};

class ClasseIntrouvableException : public ErreurScolarite {
public:
    ClasseIntrouvableException(const std::string& NomMatieres_);
};

class FichierIntrouvableException : public ErreurScolarite {
public:
    FichierIntrouvableException(const std::string& nomFichier);
};

class FormatFichierException : public ErreurScolarite {
public:
    FormatFichierException(int numeroLigne, const std::string& detail);
};

class DonneeInvalideException : public ErreurScolarite {
public:
    DonneeInvalideException(const std::string& detail);
};

class FinDeSaisieException : public ErreurScolarite {
public:
    FinDeSaisieException();
};

#endif
