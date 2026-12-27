#pragma once
#include "Equipement.h"

class PosteTravail : public Equipement {
public:
    PosteTravail(const std::string& sn, const std::string& marque, const std::string& modele,
                 int annee, double prix, const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");
    void affecterUtilisateur(const std::string& nom);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override { return "Poste de travail"; }
private:
    std::string os_;
    int ramGo_;
    std::string utilisateur_;
};
