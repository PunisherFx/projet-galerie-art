# Règles du projet

## Ce que GitHub refuse

- pousser directement sur `main` : on passe par une branche et une pull request ;
- fusionner si une vérification est rouge : compilation, tests ou relecture de Claude ;
- fusionner si un commit est signé par une IA (Claude, Copilot, Cursor...) ou poussé par un bot ;
- fusionner sans avoir la dernière version de `main` dans sa branche ;
- fusionner s'il reste un commentaire de relecture non résolu ;
- `git push --force`, sur toutes les branches : personne ne peut effacer les commits d'un autre.

Aucun accord d'un autre membre n'est demandé : **Claude relit chaque pull request tout seul**, et
recommence à chaque push. S'il trouve un vrai problème, c'est l'auteur qui corrige son code.

## Travailler

    git switch main
    git pull
    git switch -c prenom/ma-tache
    # ... commits ...
    git push -u origin prenom/ma-tache

1. Ouvrir une pull request vers `main` sur GitHub.
2. Attendre les vérifications et la relecture de Claude, quelques minutes.
3. Corriger son code, pousser, puis cliquer sur *Resolve conversation* pour chaque commentaire.
   Si Claude se trompe, répondre au commentaire pour l'expliquer et prévenir le propriétaire du repo.
4. Quand tout est vert : **Squash and merge**.

Si `main` a avancé entre-temps : bouton *Update branch* de la pull request, puis `git pull`.

## Les habitudes

- une branche = une personne = une tâche, on ne pousse pas sur la branche d'un autre ;
- on prévient le groupe avant de modifier un fichier sur lequel quelqu'un travaille ;
- on écrit son code soi-même : l'IA peut expliquer ou relire, pas faire la tâche à notre place.
  On corrige à la main, sans le bouton *Commit suggestion*, qui peut ajouter l'IA comme co-auteur ;
- l'IA peut se tromper : l'auteur doit savoir expliquer son code en soutenance.
