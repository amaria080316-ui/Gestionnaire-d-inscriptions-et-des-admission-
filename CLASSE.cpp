#include"CLASSE.h"

CLASSE::CLASSE(const std::string& nom):nom_(nom){

}

std::string CLASSE::getNom() const {
    return nom_;
}
void Classe::ajouterEtudiant(const Etudiant& etudiant) {
    etudiants_.push_back(etudiant);

}
CLASSE::MoyenneClasse(const std::vector<MATIERE>& liste){
  //METTRE LESELEMENT A ZERO POU APRES INFUER
    double SomNoteEl=0;
    int SomEl=0;
    for(ETUDIANT E:etudiant){
        if (e.aDesNotes()) {
            //DURANT LE PACOUR DES ETUDIANT(OBJET)AVEC LES NOM QUE NOUS AVON DANS NOTRE DICTIONAIR(NomMatEd)
            SomNoteEl=SomNoteEl+E.moyenne;
            SomEl=SomEl+1;
        }
        if (SomEl > 0) {
        return SomNoteEl / SomEl;
        }
        return 0;

}
std::vector<ETUDIANT> ClASSE::Classement(const std::vector<Matiere>& liste) const {
    std::vector<ETUDIANT> copie = etudiants_;      // on trie une COPIE

    // sort a besoin qu'on lui dise "a passe avant b" quand a.moyenne > b.moyenne
    std::sort(copie.begin(), copie.end(),
              [&liste](const ETUDIANT& a, const ETUDIANT& b) {
                  return a.Moyenne(liste) > b.Moyenne(liste);
              });

    return copie;
}


