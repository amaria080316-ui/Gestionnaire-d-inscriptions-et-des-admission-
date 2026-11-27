#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

#include "Ecole.h"
#include "ErreurScolarite.h"

static int echecs = 0;

static void verifier(bool condition, const std::string& description) {
    std::cout << (condition ? "[OK]    " : "[ECHEC] ") << description << "\n";
    if (!condition) {
        echecs = echecs + 1;
    }
}

static bool proche(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    Ecole ecole("test_temporaire.txt");
    ecole.ajouterMatiere("Maths", 4);
    ecole.ajouterMatiere("Francais", 3);
    ecole.ajouterEtudiant("E1", "Dupont", "Jean", "3eme");
    ecole.ajouterEtudiant("E2", "Martin", "Claire", "3eme");
    ecole.saisirNote("E1", "Maths", 14.5);
    ecole.saisirNote("E1", "Francais", 12);
    ecole.saisirNote("E2", "Maths", 17);

    verifier(proche(ecole.moyenneEtudiant("E1"), 94.0 / 7.0), "moyenne ponderee de E1 = 94/7");
    verifier(proche(ecole.moyenneEtudiant("E2"), 17.0), "moyenne de E2 (une seule matiere)");
    verifier(proche(ecole.moyenneClasse("3eme"), (94.0 / 7.0 + 17.0) / 2.0), "moyenne de la classe");

    std::vector<Etudiant> liste = ecole.classement("3eme");
    verifier(liste.size() == 2 && liste[0].getMatricule() == "E2", "classement : E2 devant E1");

    bool lance = false;
    try { ecole.saisirNote("E1", "Maths", 21); } catch (const NoteInvalideException&) { lance = true; }
    verifier(lance, "note 21 refusee");

    lance = false;
    try { ecole.saisirNote("E1", "Maths", -1); } catch (const NoteInvalideException&) { lance = true; }
    verifier(lance, "note negative refusee");

    lance = false;
    try { ecole.saisirNote("ZZZ", "Maths", 10); } catch (const EtudiantIntrouvableException&) { lance = true; }
    verifier(lance, "matricule inexistant refuse");

    lance = false;
    try { ecole.saisirNote("E1", "Chimie", 10); } catch (const MatiereIntrouvableException&) { lance = true; }
    verifier(lance, "matiere inexistante refusee");

    lance = false;
    try { ecole.ajouterMatiere("Physique", 0); } catch (const CoefficientInvalideException&) { lance = true; }
    verifier(lance, "coefficient 0 refuse");

    lance = false;
    try { ecole.ajouterEtudiant("E1", "Autre", "Nom", "3eme"); } catch (const DonneeInvalideException&) { lance = true; }
    verifier(lance, "matricule en double refuse");

    ecole.sauvegarder();
    Ecole copie("test_temporaire.txt");
    copie.charger();
    verifier(proche(copie.moyenneEtudiant("E1"), ecole.moyenneEtudiant("E1")), "sauvegarde puis rechargement fideles");
    verifier(copie.classement("3eme").size() == 2, "etudiants recharges");

    lance = false;
    Ecole absente("fichier_qui_n_existe_pas.txt");
    try { absente.charger(); } catch (const FichierIntrouvableException&) { lance = true; }
    verifier(lance, "fichier introuvable signale");

    ecole.supprimerEtudiant("E2");
    verifier(ecole.classement("3eme").size() == 1, "suppression d'un etudiant");

    std::remove("test_temporaire.txt");
    std::cout << (echecs == 0 ? "\nTous les tests passent.\n" : "\nDes tests ont echoue.\n");
    return echecs == 0 ? 0 : 1;
}
