
#include "ERREURSCOLARITE.h"

ERREURSCOLARITE::ERREURSCOLARITE(const std::string& message)
    : std::runtime_error(message) {}

NoteInvalideException::NoteInvalideException()
    : ERREURSCOLARITE("Note invalide : elle doit etre comprise entre 0 et 20.") {}

CoefficientInvalideException::CoefficientInvalideException()
    : ERREURSCOLARITE("Coefficient invalide : il doit etre strictement positif.") {}

EtudiantIntrouvableException::EtudiantIntrouvableException(const std::string& matricule)
    : ERREURSCOLARITE("Aucun etudiant avec le matricule '" + matricule + "'.") {}

MatiereIntrouvableException::MatiereIntrouvableException(const std::string& NomMatieres_)
    : ERREURSCOLARITE("La matiere '" + NomMatieres_ + "' n'existe pas.") {}

ClasseIntrouvableException::ClasseIntrouvableException(const std::string& NomMatieres_)
    : ERREURSCOLARITE("La classe '" + NomMatieres_ + "' n'existe pas.") {}

FichierIntrouvableException::FichierIntrouvableException(const std::string& nomFichier)
    : ERREURSCOLARITE("Fichier de donnees introuvable : '" + nomFichier + "'.") {}

FormatFichierException::FormatFichierException(int numeroLigne, const std::string& detail)
    : ERREURSCOLARITE("Fichier invalide, ligne " + std::to_string(numeroLigne) +
                      " : " + detail) {}

DonneeInvalideException::DonneeInvalideException(const std::string& detail)
    : ERREURSCOLARITE("Donnee invalide : " + detail) {}

FinDeSaisieException::FinDeSaisieException()
    : ERREURSCOLARITE("Fin de la saisie.") {}
