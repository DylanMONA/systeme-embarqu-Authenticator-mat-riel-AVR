#Authenticator matériel AVR (ECC / EEPROM / UART)
#Présentation

Ce projet implémente un authenticator matériel léger basé sur un microcontrôleur AVR.
Il permet de créer, stocker et utiliser des identifiants sécurisés en utilisant la cryptographie à courbe elliptique (ECC).

L’authenticator communique via UART et stocke les clés privées de manière sécurisée dans l’EEPROM interne.

Ce projet est inspiré du fonctionnement des clés d’authentification FIDO/U2F.

#Fonctionnalités

Génération de paires de clés ECC (micro-ecc)

Stockage sécurisé des credentials en EEPROM

Recherche de credentials via App ID

Signature cryptographique de challenges

Vérification de présence utilisateur via bouton

Mode basse consommation avec réveil par UART

Gestion complète des credentials

Communication via interface série UART

#Matériel requis

Microcontrôleur AVR (testé sur ATmega328P, 16 MHz)

Adaptateur USB ↔ UART

Bouton poussoir (validation utilisateur)

LED (indication visuelle)

EEPROM interne



#Dépendances logicielles

AVR-GCC

AVR Libc

Bibliothèque micro-ecc

#Bibliothèques incluses dans le projet :

micro-ecc (cryptographie ECC)

Driver UART

Gestionnaire EEPROM

Initialisation des courbes ECC

Gestion LED et bouton
# systeme-embarqu-Authenticator-mat-riel-AVR
