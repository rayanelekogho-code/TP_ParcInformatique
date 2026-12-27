#pragma once
#include "Equipement.h"

class Serveur : public Equipement {
public:
    Serveur(const std::string& sn, const std::string& marque, const std::string& modele,
            int annee, double prix, int nbCoeurs, double stockageTo, bool estVirtualise);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override { return "Serveur"; }
private:
    int nbCoeurs_;
    double stockageTo_;
    bool estVirtualise_;
};
