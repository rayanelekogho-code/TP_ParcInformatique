#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"
#include <iostream>
#include <stdexcept>

static void resume(const ParcInformatique& parc) {
    std::cout << "Cout total d'acquisition : " << parc.calculerCoutTotalAcquisition() << " DH\n"
              << "Cout annuel de maintenance : " << parc.calculerCoutTotalMaintenance() << " DH\n"
              << "Equipements actifs en memoire : " << Equipement::getNbEquipementsActifs() << '\n';
}

int main() {
    std::cout << "=== CYCLE DE VIE ===\nAvant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    Equipement::activerTrace(true);
    {
        Serveur pile("TEST-1", "Dell", "T40", 2022, 5000, 8, 2, false);
        Serveur copie(pile);
        auto tas = std::make_unique<Serveur>("TEST-2", "Dell", "R750", 2024, 5000, 32, 4, true);
        std::cout << "Dans le bloc : " << Equipement::getNbEquipementsActifs()
                  << "\nid original=" << pile.getId() << ", id copie=" << copie.getId()
                  << "\nMaintenance 8 coeurs : " << pile.calculerCoutMaintenance()
                  << " DH, 32 coeurs : " << tas->calculerCoutMaintenance() << " DH\n";
    }
    Equipement::activerTrace(false);
    std::cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << "\n\n";

    std::cout << "=== CAS LIMITE : prix negatif ===\n";
    try {
        Serveur invalide("BAD", "X", "Y", 2024, -1, 8, 1, false);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Rejete : " << ex.what() << "\n\n";
    }

    ParcInformatique parc;
    auto poste1 = std::make_unique<PosteTravail>("DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu 24.04", 64);
    const int idPoste = poste1->getId();
    parc.ajouterEquipement(std::move(poste1));
    parc.ajouterEquipement(std::make_unique<PosteTravail>("LEN-2023-002", "Lenovo", "ThinkPad T14", 2023, 11000, "Windows 11", 16, "S. Alami"));
    parc.ajouterEquipement(std::make_unique<Serveur>("HPE-SRV-104", "HPE", "DL380", 2023, 65000, 32, 8, true));
    parc.ajouterEquipement(std::make_unique<Serveur>("DELL-SRV-205", "Dell", "R650", 2022, 48000, 16, 4, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>("CSCO-SW-09", "Cisco", "Catalyst 9200", 2022, 22000, 48, 10, "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>("CSCO-RT-10", "Cisco", "ISR 1100", 2021, 9000, 8, 1, "192.168.10.254"));

    std::cout << "=== DOUBLON ===\n"
              << (parc.ajouterEquipement(std::make_unique<Serveur>("HPE-SRV-104", "HPE", "DL360", 2024, 30000, 8, 2, false))
                  ? "Ajoute (erreur)" : "Rejete : numero de serie deja existant") << "\n\n";

    if (auto* p = dynamic_cast<PosteTravail*>(parc.rechercherParId(idPoste)))
        p->affecterUtilisateur("M. Ben Abdellah");

    Equipement* serveur = parc.rechercherParNumeroSerie("HPE-SRV-104");
    Equipement* switchReseau = parc.rechercherParNumeroSerie("CSCO-SW-09");
    if (serveur) serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
    if (switchReseau) {
        switchReseau->changerEtat(EtatEquipement::HORS_SERVICE);
        std::cout << "=== REFORME ===\nMaintenance du switch : " << switchReseau->calculerCoutMaintenance() << " DH\n";
        try {
            switchReseau->changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::logic_error& ex) {
            std::cout << ex.what() << "\n\n";
        }
    }

    std::cout << "=== INVENTAIRE COMPLET ===\n";
    parc.afficherInventaire();
    std::cout << "\n=== EQUIPEMENTS EN SERVICE ===\n";
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);
    std::cout << "\n=== RECAPITULATIF ===\n";
    resume(parc);

    std::cout << "\n=== SUPPRESSION de l'ID " << idPoste << " ===\n"
              << (parc.supprimerEquipement(idPoste) ? "Supprime" : "Introuvable") << '\n';
    resume(parc);
    std::cout << "Suppression d'un ID inexistant : "
              << (parc.supprimerEquipement(999) ? "Supprime" : "Introuvable") << '\n';
    return 0;
}
