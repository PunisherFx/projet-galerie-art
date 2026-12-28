# Règles du projet

## Ce que GitHub refuse

- pousser directement sur `main`, même pour le propriétaire du repo ;
- forcer un push (`git push --force`) sur `main`, ou supprimer `main` ;
- fusionner une pull request sans l'accord d'au moins **un autre membre** du groupe ;
- fusionner si la vérification automatique est rouge ;
- fusionner s'il reste un commentaire non résolu.

Si on ajoute du code après un accord, il faut redemander l'accord.

## Travailler, étape par étape

1. Partir d'un `main` à jour :

       git switch main
       git pull

2. Créer une branche, une par tâche :

       git switch -c feat/lp-rounding

3. Faire de petits commits, puis pousser la branche :

       git push -u origin feat/lp-rounding

4. Ouvrir une pull request vers `main` sur GitHub et demander une relecture.
5. Corriger selon les remarques, puis fusionner avec **Squash and merge**.
6. Supprimer la branche.

En cas de conflit avec `main` : `git fetch`, puis `git merge origin/main` dans sa branche.

## Noms

| Début | Pour | Exemple de branche | Exemple de commit |
|---|---|---|---|
| `feat` | une nouveauté | `feat/triangulation` | `feat: insertion d'un point` |
| `fix` | une correction | `fix/arc-orientation` | `fix: orientation des arcs` |
| `docs` | la documentation, l'UML | `docs/readme` | `docs: explique la compilation` |
| `test` | les tests | `test/graphe` | `test: copie d'un BRep` |

## Avant de demander une relecture

- le code compile sans avertissement et les tests passent ;
- la pull request ne traite qu'un seul sujet ;
- pas de copier-coller : on écrit une fonction (consigne de M. Michel) ;
- on préfère les fonctions virtuelles et les templates aux longs `if/else` et `switch` ;
- aucun fichier compilé (`.exe`, `.o`, `.class`, dossier `build`) ;
- l'auteur sait expliquer chaque ligne : elle peut être demandée en soutenance.

## Quand on relit

- on lit vraiment le code, on ne valide pas sans regarder ;
- on répond en moins de 24 h ;
- on critique le code, pas la personne, et on propose une solution ;
- si on ne comprend pas, on pose la question avant d'accepter.
