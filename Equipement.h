#pragma once
#include <string>

enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };
std::string etatToString(EtatEquipement etat);

class Equipement {
public:
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int annee, double prix);
    Equipement(const Equipement& autre);               // copie = nouvel id
    Equipement& operator=(const Equipement&) = delete; // evite de dupliquer un id
    virtual ~Equipement();

    int getId() const { return id_; }
    const std::string& getNumeroSerie() const { return numeroSerie_; }
    const std::string& getMarque() const { return marque_; }
    const std::string& getModele() const { return modele_; }
    int getAnneeAcquisition() const { return anneeAcquisition_; }
    double getPrixAchat() const { return prixAchat_; }
    EtatEquipement getEtat() const { return etat_; }

    void setPrixAchat(double prix);
    void changerEtat(EtatEquipement nouvelEtat); // std::logic_error si reforme

    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;

    static int getNbEquipementsActifs() { return nbEquipementsActifs_; }
    static void activerTrace(bool actif) { trace_ = actif; }

private:
    int id_;
    std::string numeroSerie_, marque_, modele_;
    int anneeAcquisition_;
    double prixAchat_;
    EtatEquipement etat_;

    static int prochainId_;
    static int nbEquipementsActifs_;
    static bool trace_;
};
