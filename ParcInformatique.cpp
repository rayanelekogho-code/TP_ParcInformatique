#include "ParcInformatique.h"
#include <algorithm>
#include <iostream>

static const char* const SEP = "----------------------------------------\n";

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> e) {
    if (!e || rechercherParNumeroSerie(e->getNumeroSerie())) return false;
    equipements_.push_back(std::move(e));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& e : equipements_)
        if (e->getId() == id) return e.get();
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& e : equipements_)
        if (e->getNumeroSerie() == sn) return e.get();
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    auto it = std::find_if(equipements_.begin(), equipements_.end(),
        [id](const std::unique_ptr<Equipement>& e) { return e->getId() == id; });
    if (it == equipements_.end()) return false;
    equipements_.erase(it);
    return true;
}

void ParcInformatique::afficherInventaire() const {
    for (const auto& e : equipements_) { e->afficherInfos(); std::cout << SEP; }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    for (const auto& e : equipements_)
        if (e->getEtat() == etat) { e->afficherInfos(); std::cout << SEP; }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0;
    for (const auto& e : equipements_) total += e->getPrixAchat();
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0;
    for (const auto& e : equipements_) total += e->calculerCoutMaintenance();
    return total;
}
