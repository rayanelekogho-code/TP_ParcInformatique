#pragma once
#include "Equipement.h"

class EquipementReseau : public Equipement {
public:
    EquipementReseau(const std::string& sn, const std::string& marque, const std::string& modele,
                     int annee, double prix, int nbPorts, double debitGbps,
                     const std::string& adresseIP);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override { return "Equipement reseau"; }
private:
    int nbPorts_;
    double debitGbps_;
    std::string adresseIP_;
};
