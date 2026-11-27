#include "Ecole.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "ErreurScolarite.h"

namespace {

std::string trim(const std::string& texte) {
    const char* espaces = " \t\r\n";
    std::size_t debut = texte.find_first_not_of(espaces);
    if (debut == std::string::npos) {
        return "";
    }
    std::size_t fin = texte.find_last_not_of(espaces);
    return texte.substr(debut, fin - debut + 1);
}

std::vector<std::string> decouper(const std::string& texte, char separateur) {
    std::vector<std::string> champs;
    std::string champ;
    std::istringstream flux(texte);
    while (std::getline(flux, champ, separateur)) {
        champs.push_back(trim(champ));
    }
    return champs;
}

bool convertirEnDouble(const std::string& texte, double& resultat) {
    std::string propre = trim(texte);
    for (char& c : propre) {
        if (c == ',') {
            c = '.';
        }
    }
    if (propre.empty()) {
        return false;
    }
    try {
        std::size_t position = 0;
        double valeur = std::stod(propre, &position);
        if (position != propre.size() || !std::isfinite(valeur)) {
            return false;                       // "12abc", "nan", "inf"
        }
        resultat = valeur;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void verifierChamp(const std::string& valeur, const std::string& libelle) {
    if (valeur.empty() || valeur.find(';') != std::string::npos) {
        throw DonneeInvalideException("le champ '" + libelle +
                                      "' est vide ou contient un point-virgule.");
    }
}

std::string lireLigne(const std::string& invite) {
    std::cout << invite;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        throw FinDeSaisieException();
    }
    return trim(ligne);
}

double lireNombre(const std::string& invite) {
    while (true) {
        double valeur = 0;
        if (convertirEnDouble(lireLigne(invite), valeur)) {
            return valeur;
        }
        std::cout << "Il faut un nombre, recommencez.\n";
    }
}

int lireEntier(const std::string& invite) {
    while (true) {
        std::string ligne = lireLigne(invite);
        try {
            std::size_t position = 0;
            int valeur = std::stoi(ligne, &position);
            if (position == ligne.size()) {
                return valeur;
            }
        } catch (const std::exception&) {

        }
        std::cout << "Il faut un nombre entier, recommencez.\n";
    }
}

bool lireOuiNon(const std::string& invite) {
    while (true) {
        std::string ligne = lireLigne(invite);
        if (!ligne.empty()) {
            char c = ligne[0];
            if (c == 'o' || c == 'O') return true;
            if (c == 'n' || c == 'N') return false;
        }
        std::cout << "Repondez par o (oui) ou n (non).\n";
    }
}

}
Ecole::Ecole(const std::string& nomFichier)
    : nomFichier_(nomFichier), donneesModifiees_(false) {}


Classe* Ecole::trouverClasse(const std::string& nom) {
    for (Classe& c : classes_) {
        if (c.getNom() == nom) {
            return &c;
        }
    }
    return nullptr;
}

const Classe* Ecole::trouverClasse(const std::string& nom) const {
    for (const Classe& c : classes_) {
        if (c.getNom() == nom) {
            return &c;
        }
    }
    return nullptr;
}

Etudiant* Ecole::trouverEtudiant(const std::string& matricule) {
    for (Classe& c : classes_) {
        Etudiant* e = c.trouver(matricule);
        if (e != nullptr) {
            return e;
        }
    }
    return nullptr;
}

const Etudiant* Ecole::trouverEtudiant(const std::string& matricule) const {
    for (const Classe& c : classes_) {
        const Etudiant* e = c.trouver(matricule);
        if (e != nullptr) {
            return e;
        }
    }
    return nullptr;
}

bool Ecole::matiereExiste(const std::string& nom) const {
    for (const Matiere& m : matieres_) {
        if (m.getNom() == nom) {
            return true;
        }
    }
    return false;
}

// ============================================================================
//  F1 à F4
// ============================================================================
void Ecole::ajouterEtudiant(const std::string& matricule, const std::string& nom,
                            const std::string& prenom, const std::string& classe) {
    verifierChamp(matricule, "matricule");
    verifierChamp(nom, "nom");
    verifierChamp(prenom, "prenom");
    verifierChamp(classe, "classe");

    if (trouverEtudiant(matricule) != nullptr) {
        throw DonneeInvalideException("le matricule '" + matricule + "' existe deja.");
    }

    Classe* laClasse = trouverClasse(classe);
    if (laClasse == nullptr) {
        classes_.push_back(Classe(classe));
        laClasse = &classes_.back();
    }
    laClasse->ajouterEtudiant(Etudiant(matricule, nom, prenom, classe));
    donneesModifiees_ = true;
}

void Ecole::supprimerEtudiant(const std::string& matricule) {
    for (std::size_t i = 0; i < classes_.size(); i++) {
        if (classes_[i].retirerEtudiant(matricule)) {
            if (classes_[i].taille() == 0) {
                classes_.erase(classes_.begin() + i);
                            }
            donneesModifiees_ = true;
            return;
        }
    }
    throw EtudiantIntrouvableException(matricule);
}

void Ecole::ajouterMatiere(const std::string& nom, double coefficient) {
    verifierChamp(nom, "nom de la matiere");
    if (matiereExiste(nom)) {
        throw DonneeInvalideException("la matiere '" + nom + "' existe deja.");
    }
    matieres_.push_back(Matiere(nom, coefficient));
    donneesModifiees_ = true;
}

void Ecole::saisirNote(const std::string& matricule, const std::string& nomMatiere,
                       double note) {
    Etudiant* etudiant = trouverEtudiant(matricule);
    if (etudiant == nullptr) {
        throw EtudiantIntrouvableException(matricule);
    }
    if (!matiereExiste(nomMatiere)) {
        throw MatiereIntrouvableException(nomMatiere);
    }
    etudiant->ajouterNote(nomMatiere, note);
    donneesModifiees_ = true;
}

double Ecole::moyenneEtudiant(const std::string& matricule) const {
    const Etudiant* etudiant = trouverEtudiant(matricule);
    if (etudiant == nullptr) {
        throw EtudiantIntrouvableException(matricule);
    }
    return etudiant->moyenne(matieres_);
}

double Ecole::moyenneClasse(const std::string& nomClasse) const {
    const Classe* laClasse = trouverClasse(nomClasse);
    if (laClasse == nullptr) {
        throw ClasseIntrouvableException(nomClasse);
    }
    return laClasse->moyenneClasse(matieres_);
}

std::vector<Etudiant> Ecole::classement(const std::string& nomClasse) const {
    const Classe* laClasse = trouverClasse(nomClasse);
    if (laClasse == nullptr) {
        throw ClasseIntrouvableException(nomClasse);
    }
    return laClasse->classement(matieres_);
}

void Ecole::afficherBulletin(const std::string& matricule) const {
    const Etudiant* etudiant = trouverEtudiant(matricule);
    if (etudiant == nullptr) {
        throw EtudiantIntrouvableException(matricule);
    }
    etudiant->afficherBulletin(matieres_);
}

void Ecole::afficherClassement(const std::string& nomClasse) const {
    std::vector<Etudiant> liste = classement(nomClasse);

    std::cout << "\n=== Classement de la classe " << nomClasse << " ===\n";
    int rang = 1;
    for (const Etudiant& e : liste) {
        std::cout << "  " << rang << ". " << e.getNom() << " " << e.getPrenom()
                  << " (" << e.getMatricule() << ") : ";
        if (e.aDesNotes()) {
            std::cout << e.moyenne(matieres_) << "\n";
        } else {
            std::cout << "aucune note\n";
        }
        rang = rang + 1;
    }
    std::cout << "Moyenne de la classe : " << moyenneClasse(nomClasse) << " / 20\n";
}

void Ecole::afficherDonnees() const {
    std::cout << "\n--- Matieres ---\n";
    if (matieres_.empty()) {
        std::cout << "(aucune)\n";
    }
    for (const Matiere& m : matieres_) {
        std::cout << " - " << m.getNom() << " (coefficient " << m.getCoefficient() << ")\n";
    }

    std::cout << "\n--- Classes et etudiants ---\n";
    if (classes_.empty()) {
        std::cout << "(aucun etudiant)\n";
    }
    for (const Classe& c : classes_) {
        std::cout << "Classe " << c.getNom() << " (" << c.taille() << " etudiant(s)) :\n";
        for (const Etudiant& e : c.getEtudiants()) {
            std::cout << "   " << e.getMatricule() << "  " << e.getNom() << " "
                      << e.getPrenom() << "\n";
        }
    }
}

void Ecole::sauvegarder() const {
    std::ofstream fichier(nomFichier_);
    if (!fichier) {
        throw ErreurScolarite("Impossible d'ecrire dans le fichier '" + nomFichier_ + "'.");
    }

    fichier << std::setprecision(10);
    fichier << "# Donnees de scolarite (format : TYPE;champ1;champ2;...)\n";

    for (const Matiere& m : matieres_) {
        fichier << "MATIERE;" << m.getNom() << ";" << m.getCoefficient() << "\n";
    }
    for (const Classe& c : classes_) {
        for (const Etudiant& e : c.getEtudiants()) {
            fichier << "ETUDIANT;" << e.getMatricule() << ";" << e.getNom() << ";"
                    << e.getPrenom() << ";" << e.getClasse() << "\n";
            for (const auto& ligne : e.getNotes()) {
                fichier << "NOTE;" << e.getMatricule() << ";" << ligne.first << ";"
                        << ligne.second << "\n";
            }
        }
    }

    fichier.flush();
    if (!fichier) {
        throw ErreurScolarite("Erreur pendant l'ecriture du fichier '" + nomFichier_ + "'.");
    }
}

void Ecole::chargerLigne(const std::vector<std::string>& champs) {
    if (champs.empty()) {
        throw ErreurScolarite("ligne vide.");
    }
    const std::string& type = champs[0];

    if (type == "MATIERE") {
        if (champs.size() != 3) {
            throw ErreurScolarite("MATIERE attend 3 champs (MATIERE;nom;coefficient).");
        }
        double coefficient = 0;
        if (!convertirEnDouble(champs[2], coefficient)) {
            throw ErreurScolarite("coefficient non numerique : '" + champs[2] + "'.");
        }
        ajouterMatiere(champs[1], coefficient);
    } else if (type == "ETUDIANT") {
        if (champs.size() != 5) {
            throw ErreurScolarite("ETUDIANT attend 5 champs (ETUDIANT;matricule;nom;prenom;classe).");
        }
        ajouterEtudiant(champs[1], champs[2], champs[3], champs[4]);
    } else if (type == "NOTE") {
        if (champs.size() != 4) {
            throw ErreurScolarite("NOTE attend 4 champs (NOTE;matricule;matiere;note).");
        }
        double note = 0;
        if (!convertirEnDouble(champs[3], note)) {
            throw ErreurScolarite("note non numerique : '" + champs[3] + "'.");
        }
        saisirNote(champs[1], champs[2], note);
    } else {
        throw ErreurScolarite("type d'enregistrement inconnu : '" + type + "'.");
    }
}

void Ecole::charger() {
    std::ifstream fichier(nomFichier_);
    if (!fichier) {
        throw FichierIntrouvableException(nomFichier_);
    }

    Ecole temporaire(nomFichier_);
    std::string ligne;
    int numeroLigne = 0;

    while (std::getline(fichier, ligne)) {
        numeroLigne = numeroLigne + 1;
        ligne = trim(ligne);
        if (ligne.empty() || ligne[0] == '#') {
            continue;
        }
        try {
            temporaire.chargerLigne(decouper(ligne, ';'));
        } catch (const ErreurScolarite& e) {
            throw FormatFichierException(numeroLigne, e.what());
        }
    }

    matieres_ = temporaire.matieres_;
    classes_ = temporaire.classes_;
    donneesModifiees_ = false;
}

void Ecole::afficherMenu() const {
    std::cout << "\n========== GESTION DE LA SCOLARITE ==========\n"
              << "  1. Ajouter un etudiant\n"
              << "  2. Supprimer un etudiant\n"
              << "  3. Ajouter une matiere\n"
              << "  4. Saisir une note\n"
              << "  5. Bulletin et moyenne d'un etudiant\n"
              << "  6. Moyenne d'une classe\n"
              << "  7. Classement d'une classe\n"
              << "  8. Sauvegarder les donnees\n"
              << "  9. Recharger les donnees depuis le fichier\n"
              << " 10. Afficher les matieres et les etudiants\n"
              << "  0. Quitter\n"
              << "=============================================\n";
}

void Ecole::lancerMenu() {
    bool continuer = true;
    while (continuer) {
        afficherMenu();
        try {
            int choix = lireEntier("Votre choix : ");
            switch (choix) {
                case 1:  actionAjouterEtudiant();   break;
                case 2:  actionSupprimerEtudiant(); break;
                case 3:  actionAjouterMatiere();    break;
                case 4:  actionSaisirNote();        break;
                case 5:  actionBulletin();          break;
                case 6:  actionMoyenneClasse();     break;
                case 7:  actionClassement();        break;
                case 8:  actionSauvegarder();       break;
                case 9:  actionCharger();           break;
                case 10: afficherDonnees();         break;
                case 0:
                    actionQuitter();
                    continuer = false;
                    break;
                default:
                    std::cout << "Choix inconnu : tapez un nombre du menu.\n";
            }
        } catch (const FinDeSaisieException&) {
            std::cout << "\nFin de la saisie : arret du programme.\n";
            continuer = false;
        } catch (const ErreurScolarite& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }
    std::cout << "Au revoir !\n";
}

void Ecole::actionAjouterEtudiant() {
    std::string matricule = lireLigne("Matricule : ");
    std::string nom = lireLigne("Nom : ");
    std::string prenom = lireLigne("Prenom : ");
    std::string classe = lireLigne("Classe : ");
    ajouterEtudiant(matricule, nom, prenom, classe);
    std::cout << "Etudiant ajoute.\n";
}

void Ecole::actionSupprimerEtudiant() {
    std::string matricule = lireLigne("Matricule a supprimer : ");
    supprimerEtudiant(matricule);
    std::cout << "Etudiant supprime.\n";
}

void Ecole::actionAjouterMatiere() {
    std::string nom = lireLigne("Nom de la matiere : ");
    double coefficient = lireNombre("Coefficient (> 0) : ");
    ajouterMatiere(nom, coefficient);
    std::cout << "Matiere ajoutee.\n";
}

void Ecole::actionSaisirNote() {
    std::string matricule = lireLigne("Matricule : ");
    std::string matiere = lireLigne("Matiere : ");
    double note = lireNombre("Note (0 a 20) : ");
    saisirNote(matricule, matiere, note);
    std::cout << "Note enregistree.\n";
}

void Ecole::actionBulletin() const {
    std::string matricule = lireLigne("Matricule : ");
    afficherBulletin(matricule);
}

void Ecole::actionMoyenneClasse() const {
    std::string classe = lireLigne("Classe : ");
    std::cout << "Moyenne de la classe " << classe << " : "
              << moyenneClasse(classe) << " / 20\n";
}

void Ecole::actionClassement() const {
    std::string classe = lireLigne("Classe : ");
    afficherClassement(classe);
}

void Ecole::actionSauvegarder() {
    sauvegarder();
    donneesModifiees_ = false;
    std::cout << "Donnees sauvegardees dans '" << nomFichier_ << "'.\n";
}

void Ecole::actionCharger() {
    charger();
    std::cout << "Donnees rechargees depuis '" << nomFichier_ << "'.\n";
}

void Ecole::actionQuitter() {
    if (donneesModifiees_ &&
        lireOuiNon("Des modifications ne sont pas sauvegardees. Sauvegarder ? (o/n) : ")) {
        actionSauvegarder();
    }
}
