// ============================================================================
//  Ecole.h : le « chef d'orchestre » (GestionnaireScolarite)
//  Elle possède les matières et les classes, fait les opérations F1 à F9,
//  gère le fichier de données et pilote le menu (F11).
// ============================================================================
#ifndef ECOLE_H
#define ECOLE_H

#include <string>
#include <vector>

#include "Classe.h"
#include "Etudiant.h"
#include "Matiere.h"

class Ecole {
private:
    std::string nomFichier_;            // nom du fichier de données
    std::vector<Matiere> matieres_;     // les matières enseignées
    std::vector<Classe> classes_;       // les classes (chacune contient ses étudiants)
    bool donneesModifiees_;             // vrai s'il y a des changements non sauvegardés

    // ---- Outils internes (utilisés seulement par Ecole) ----
    Classe* trouverClasse(const std::string& nom);
    const Classe* trouverClasse(const std::string& nom) const;
    Etudiant* trouverEtudiant(const std::string& matricule);
    const Etudiant* trouverEtudiant(const std::string& matricule) const;
    bool matiereExiste(const std::string& nom) const;
    void chargerLigne(const std::vector<std::string>& champs);

    // ---- Une méthode par entrée du menu ----
    void afficherMenu() const;
    void actionAjouterEtudiant();
    void actionSupprimerEtudiant();
    void actionAjouterMatiere();
    void actionSaisirNote();
    void actionBulletin() const;
    void actionMoyenneClasse() const;
    void actionClassement() const;
    void actionSauvegarder();
    void actionCharger();
    void actionQuitter();

public:
    Ecole(const std::string& nomFichier);

    // F1 à F4
    void ajouterEtudiant(const std::string& matricule, const std::string& nom,
                         const std::string& prenom, const std::string& classe);
    void supprimerEtudiant(const std::string& matricule);
    void ajouterMatiere(const std::string& nom, double coefficient);
    void saisirNote(const std::string& matricule, const std::string& nomMatiere, double note);

    // F5 à F7
    double moyenneEtudiant(const std::string& matricule) const;
    double moyenneClasse(const std::string& nomClasse) const;
    std::vector<Etudiant> classement(const std::string& nomClasse) const;

    // Affichages
    void afficherBulletin(const std::string& matricule) const;
    void afficherClassement(const std::string& nomClasse) const;
    void afficherDonnees() const;

    // F8 et F9
    void sauvegarder() const;
    void charger();

    // F11
    void lancerMenu();
};

#endif
