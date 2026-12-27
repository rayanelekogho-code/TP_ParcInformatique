#include "EquipementReseau.h"
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& sn, const std::string& marque,
    const std::string& modele, int annee, double prix, int nbPorts, double debitGbps,
    const std::string& adresseIP)
    : Equipement(sn, marque, modele, annee, prix), nbPorts_(nbPorts),
      debitGbps_(debitGbps), adresseIP_(adresseIP) {
    if (nbPorts_ <= 0 || debitGbps_ <= 0)
        throw std::invalid_argument("Caracteristiques reseau invalides");
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return getPrixAchat() * 0.07 + (debitGbps_ >= 10.0 ? nbPorts_ * 5.0 : 0.0);
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts_ << " | Debit=" << debitGbps_
              << " Gbps | IP Admin=" << adresseIP_ << '\n';
}
