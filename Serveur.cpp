#include "Serveur.h"
#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& sn, const std::string& marque, const std::string& modele,
    int annee, double prix, int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(sn, marque, modele, annee, prix), nbCoeurs_(nbCoeurs),
      stockageTo_(stockageTo), estVirtualise_(estVirtualise) {
    if (nbCoeurs_ <= 0 || stockageTo_ <= 0)
        throw std::invalid_argument("Caracteristiques serveur invalides");
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return getPrixAchat() * 0.10 + (nbCoeurs_ > 16 ? (nbCoeurs_ - 16) * 15.0 : 0.0);
}

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: CPU=" << nbCoeurs_ << " coeurs | Stockage=" << stockageTo_
              << " To | Virtualise=" << (estVirtualise_ ? "Oui" : "Non") << '\n';
}
