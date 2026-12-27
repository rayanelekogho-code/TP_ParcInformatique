# Compte-rendu : gestion d'un parc informatique

## Partie 1 : analyse
**1.1 a)** En C : une `struct` avec un champ `type` et une `union`. Rien n'empêche de lire le mauvais membre de l'`union` (données incohérentes), et le code se remplit de `switch`. Des structures distinctes évitent cela mais dupliquent les champs communs.

**b)** Une fonction avec un `switch(type)`. Ajouter un Onduleur oblige à modifier l'énumération, l'`union` et chaque `switch`, au risque d'en oublier un.

**c)** En C, n'importe quel code peut écrire `eq.etat = EN_SERVICE`. En C++, `etat_` est privé et seul `changerEtat()` le modifie : la règle est contrôlée à un seul endroit.

**1.2 Classes**
| Classe | Rôle | Attributs | Méthodes principales |
|---|---|---|---|
| Equipement (abstraite) | partie commune | id, numeroSerie, marque, modele, annee, prix, etat | changerEtat, afficherInfos, calculerCoutMaintenance |
| PosteTravail | poste utilisateur | os, ramGo, utilisateur | affecterUtilisateur |
| Serveur | hébergement | nbCoeurs, stockageTo, estVirtualise | redéfinitions |
| EquipementReseau | interconnexion | nbPorts, debitGbps, adresseIP | redéfinitions |
| ParcInformatique | gestionnaire | vector de unique_ptr | ajouter, rechercher, supprimer, afficher, totaux |

**1.3 Schéma**
```
ParcInformatique <>---- 0..* Equipement (abstraite)   (composition)
                                  ^
              +-------------------+-------------------+
         PosteTravail          Serveur         EquipementReseau     (héritage)
```

## Partie 2
**2.2** Les getters sont `const` car ils ne modifient pas l'objet et doivent pouvoir être appelés sur un objet constant. Un changement d'état refusé lève `std::logic_error`. Il n'y a pas de `setNumeroSerie`, pour préserver l'unicité dans le parc.

**2.3** L'id identifie l'objet pendant toute sa vie. Un `setId` permettrait des doublons et casserait l'invariant « id unique ».

## Partie 3
**3.4** La liste d'initialisation construit directement l'attribut. Une affectation dans le corps vient après une première initialisation. La liste est obligatoire pour un membre `const`, une référence, un membre sans constructeur par défaut ou une classe mère sans constructeur par défaut.

Remarque : les tests des parties 2 et 3 utilisent des classes dérivées, car `Equipement` est abstraite dans la version finale.

## Partie 4
**4.4** `protected` rend un membre accessible aux classes dérivées mais pas à l'extérieur. Garder les attributs `private` évite qu'une classe fille contourne les validations et permet de changer la représentation interne sans toucher aux filles.

## Partie 5
**5.2** Sans destructeur virtuel, `delete` sur un `Equipement*` pointant vers un `Serveur` est un **comportement indéfini**. En pratique, le destructeur de `Serveur` risque de ne pas être appelé, d'où des fuites possibles.

**5.4** Aucune modification de `ParcInformatique` : on crée `ImprimanteReseau` héritant de `Equipement` et on redéfinit ses méthodes. Le gestionnaire ne connaît que la classe de base (principe ouvert/fermé).

## Partie 6
**6.2 a)** Ajout : O(n) (recherche du doublon, puis `push_back` en O(1) amorti). Recherche par id : O(n). Suppression : O(n). Coût total de maintenance : O(n).

**b)** `std::unordered_map<int, std::unique_ptr<Equipement>>` : recherche en O(1) en moyenne (O(n) au pire). `std::map` garantit O(log n). Pour l'unicité du numéro de série, ajouter un `unordered_set`.

**c)** La vtable ajoute un coût constant à chaque appel. Le parcours dépend du nombre d'équipements : n appels en O(1) donnent O(n).

**6.3 Synthèse**
- **Sécurité des données :** en C, les champs d'une `struct` sont modifiables partout. En C++, l'encapsulation et les constructeurs garantissent des objets valides.
- **Lisibilité :** en C, les traitements sont séparés des données et pleins de `switch`. En C++, chaque classe regroupe ses données et son comportement.
- **Mémoire :** en C, chaque `malloc` exige un `free` manuel. En C++, `unique_ptr` et les destructeurs libèrent automatiquement.
- **Évolution :** en C, un nouveau type impose de modifier du code existant. En C++, on ajoute une classe.
- La POO demande plus de fichiers et de conception au départ, mais reste plus facile à maintenir quand le projet grandit.

## Note sur l'exemple du sujet
Les montants de maintenance de l'exemple (section 8.2) sont indicatifs et ne suivent pas les formules de la section 5. Le programme applique les formules.
