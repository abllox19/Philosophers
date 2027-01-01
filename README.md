# Philosophers - le dîner des philosophes

Projet de l'école 42 : des philosophes autour d'une table alternent entre manger, dormir et penser, chacun avec une fourchette à sa gauche et une à sa droite. Il faut les faire tourner en threads sans qu'aucun ne meure de faim, et détecter la mort quand elle arrive.

## Comment c'est fait

- un thread par philosophe, un mutex par fourchette
- un mutex par philosophe pour son état (nombre de repas, dernière fois qu'il a mangé)
- un mutex dédié à l'affichage, pour que les messages ne se mélangent pas
- le thread principal surveille les philosophes et arrête tout dès que l'un meurt
- nombre de repas maximum en option : le programme s'arrête quand tout le monde a assez mangé

## Affichage

    timestamp_en_ms philo_id action

Par exemple :

    0 1 has taken a fork
    0 1 is eating
    200 1 is sleeping

## Lancement

    ./philo <nombre_de_philosophes> <temps_mourir> <temps_manger> <temps_dormir> [nombre_de_repas]

Les temps sont en millisecondes.

## Gestion des erreurs

Arguments manquants, non numériques, nuls, négatifs ou hors de la plage int : message d'erreur et code de sortie 1.

## Compilation

    make

## Vérifications faites

- compile avec -Wall -Wextra -Werror, sans un warning
- passé sous ThreadSanitizer sur plusieurs scénarios, avec et sans mort : aucune data race
- mort détectée au bon moment (un philosophe seul, ou des temps trop serrés), et arrêt propre quand la limite de repas est atteinte
