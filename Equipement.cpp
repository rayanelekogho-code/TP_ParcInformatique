#include "Equipement.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId_ = 1;
int Equipement::nbEquipementsActifs_ = 0;
bool Equipement::trace_ = false;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE: return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE: return "Hors service";
    }
    return "Inconnu";
}

Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int annee, double prix)
    : id_(0), numeroSerie_(numeroSerie), marque_(marque), modele_(modele),
      anneeAcquisition_(annee), prixAchat_(prix), etat_(EtatEquipement::EN_SERVICE) {
    if (numeroSerie_.empty()) throw std::invalid_argument("Numero de serie vide");
    if (prix <= 0) throw std::invalid_argument("Prix d'achat invalide");
    if (annee < 1990) throw std::invalid_argument("Annee d'acquisition invalide");
    id_ = prochainId_++;
    ++nbEquipementsActifs_;
}

Equipement::Equipement(const Equipement& a)
    : id_(prochainId_++), numeroSerie_(a.numeroSerie_), marque_(a.marque_),
      modele_(a.modele_), anneeAcquisition_(a.anneeAcquisition_),
      prixAchat_(a.prixAchat_), etat_(a.etat_) {
    ++nbEquipementsActifs_;
}

Equipement::~Equipement() {
    --nbEquipementsActifs_;
    if (trace_) std::cout << "  [trace] destruction de l'equipement #" << id_ << '\n';
}

void Equipement::setPrixAchat(double prix) {
    if (prix <= 0) throw std::invalid_argument("Prix d'achat invalide");
    prixAchat_ = prix;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat_ == EtatEquipement::HORS_SERVICE)
        throw std::logic_error("Equipement reforme : changement d'etat refuse");
    etat_ = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id_ << "] " << getCategorie() << " | SN: " << numeroSerie_
              << " | " << marque_ << ' ' << modele_ << " (" << anneeAcquisition_ << ")\n"
              << std::fixed << std::setprecision(2)
              << "Etat: " << etatToString(etat_) << " | Prix achat: " << prixAchat_
              << " DH | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}
