#include "ETUDIANT.h"
#include "EXCEPTION.h"

ETUDIANT::ETUDIANT(const std::string& matricule, const std::string& Nom,const std::string& Prenom, const std::string& Classe): matricule_(matricule), Nom_(Nom), Prenom_(Prenom), Classe_(Classe) {

}

std::string getMatricule() const{ return matricule_};
std::string getNom() const { return Nom_};
std::string getPrenom() const{ return Prenom_};
std::string getClasse() const{ return Clase_};

void ETUDIANT::Ajouternote(string NomMatiere,double note){
    if (note < 0 || note > 20) {
        throw NoteInvalideException();
    }

    //VU QUE CES UN DICTION ON REMPLACE LES VALEUR GRACE AUX CLE
    notes_[NomMatiere]=note;
}

    bool Etudiant::aDesNotes() const {
        return !notes_.empty();
        }

double ETUDIANT:: Moyenne(const std::vector<MATIERE>& liste)const{
    //METTRE LESELEMENT A ZERO POU APRES INFUER
    double SomNotes=0;
    double Somcoef=0;

    //MTN ON VA PARCOURRI CHAUE LIGNE DE NOTRE DICTIONAIR
    for(const auto& ligne:notes_){
        //NomMatEd=nom de la matiere de l'etudiant aussi "linge." est un commande propre au dictionaire
        std::string NomMatEd=ligne.first;
        double NotEd=ligne.second;

        //pour les different objet que on aurait creere avec la clasee MATIERE les pacouriir puis nous revenir
        for(const MATIERE& M:liste){
            //DURANT LE PACOUR COMAPRE LE NOM DES MATIETRE(OBJET)AVEC LES NOM QUE NOUS AVON DANS NOTRE DICTIONAIR(NomMatEd)
            if(M.getNomMatieres == NomMatEd){
                    SomNote=SomNote+(NotEd*M.getCoefficients);
                    Somcoef=Somcoef+(M.getCoefficients);
            }
        }
    }
    //Apres que ca est recuoere tout les valeur et aussi fair ls somme au vien faire le callcule
    if(Somcoef>0){
        return SomNote/Somcoef;
    }
    retur 0
}
