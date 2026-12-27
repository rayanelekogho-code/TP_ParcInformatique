#include "PosteTravail.h"
#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& sn, const std::string& marque,
    const std::string& modele, int annee, double prix, const std::string& os,
    int ramGo, const std::string& utilisateur)
    : Equipement(sn, marque, modele, annee, prix), os_(os), ramGo_(ramGo),
      utilisateur_(utilisateur) {
    if (ramGo_ <= 0) throw std::invalid_argument("RAM invalide");
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    utilisateur_ = nom.empty() ? "Non affecte" : nom;
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return getPrixAchat() * 0.05 + (ramGo_ > 32 ? 25.0 : 0.0);
}

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: OS=" << os_ << " | RAM=" << ramGo_
              << " Go | Utilisateur=" << utilisateur_ << '\n';
}
