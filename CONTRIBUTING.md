# Règles du projet

## Ce que GitHub refuse

- pousser directement sur `main` : on passe par une branche et une pull request ;
- fusionner si la vérification automatique est rouge (compilation et tests) ;
- fusionner sans avoir la dernière version de `main` dans sa branche ;
- fusionner s'il reste un commentaire de relecture non résolu ;
- `git push --force`, sur toutes les branches : personne ne peut effacer les commits d'un autre.

Aucun accord d'un autre membre n'est demandé : **la relecture est faite par Copilot ou Claude**.

## Travailler

    git switch main
    git pull
    git switch -c prenom/ma-tache
    # ... commits ...
    git push -u origin prenom/ma-tache

1. Ouvrir une pull request vers `main` sur GitHub.
2. Demander la relecture à Copilot (*Reviewers* → *Copilot*), ou à Claude en lui donnant le lien.
3. Corriger ce qui est juste, puis cliquer sur *Resolve conversation* pour chaque commentaire.
4. Quand tout est vert : **Squash and merge**.

Si `main` a avancé entre-temps : bouton *Update branch* de la pull request, puis `git pull`.

## Trois habitudes

- une branche = une personne = une tâche, on ne pousse pas sur la branche d'un autre ;
- on prévient le groupe avant de modifier un fichier sur lequel quelqu'un travaille ;
- l'IA peut se tromper : l'auteur doit savoir expliquer son code en soutenance.
