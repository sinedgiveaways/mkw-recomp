# MKW Together — mémoire partagée

Lire ce fichier avec [AGENTS.md](../../AGENTS.md). Pour une IA sans découverte automatique, ouvrir le dépôt
`sinedgiveaways/mkw-recomp` sur la branche `mkw-together` et lui donner cette consigne :

> Lis AGENTS.md et docs/project/ai-memory.md. Vérifie la branche, le commit et les sources utiles.
> Résume en français ce qui est établi pour ma demande. Après vérification, consigne toute découverte durable.

## Où on en est (14/12/2026)

À relire en premier par l'IA qui prend le relais ; mettre à jour quand un point change.

- **Dépôts** :
  - `sinedgiveaways/mkw-recomp`, fork public de `adriadam10/mkw-recomp` : le code. **Le travail se fait sur la
    branche `mkw-together`**, pas sur `main` (resté au 14/11/2026, à l'état de l'amont).
  - `sinedgiveaways/mkw-remote-together` : la page des joueurs (README, images) et les releases ; les joueurs y
    ouvrent leurs issues, et le bouton de rapport de bug du jeu y mène.
  - `sinedgiveaways/mkw-analysis`, **privé** : diagnostics, captures et fichiers tirés du jeu, sur la release
    `analysis-data` (voir « Échanger des données »).
- **Version publiée** : MKW Together 0.10 (04/12/2026), bâtie sur mkw-recomp 0.1.23, Mario Kart World 1.9.0, avec un
  paquet pour les processeurs sans AVX2. Détail dans [CHANGELOG.md](../../CHANGELOG.md).
- **Travail ouvert** : [roadmap](roadmap.md). Aucune issue ouverte sur `mkw-remote-together` au 14/12/2026.
- **Branches** hors de `mkw-together` : `mkw-together-v0.1.22-base`, `-clean` et `-test` (04/12, étapes de la mise à
  niveau vers 0.1.22-0.1.23), `steam-remote-play` et `steam-rpt*` (14-19/11, versions plus anciennes). Probablement
  dépassées par `mkw-together` : à vérifier avant de les supprimer.

## Échanger des données

Le mainteneur dépose ses archives (`.7z`, ZIP de diagnostic) sur la release `analysis-data` de
`sinedgiveaways/mkw-analysis`. L'IA doit avoir ce dépôt dans les dépôts autorisés de sa connexion GitHub.

- Lister : `gh api repos/sinedgiveaways/mkw-analysis/releases/tags/analysis-data --jq '.assets[]|"\(.id) \(.name)"'`
- Télécharger : `gh api -H "Accept: application/octet-stream" repos/sinedgiveaways/mkw-analysis/releases/assets/<id>`
  (`gh release download` échoue dans certains environnements).
- Supprimer quand plus aucune piste ouverte n'en a besoin :
  `gh api -X DELETE repos/sinedgiveaways/mkw-analysis/releases/assets/<id>`.
- Ne jamais déposer de données du jeu dans un dépôt public, ni dans git (règle d'AGENTS.md).

## Repères historiques vérifiables

(Aucune entrée pour l'instant. Ajouter la plus récente en haut de cette section.)

## Transmettre une découverte

Garder ici un résumé court et un lien vers la preuve ou la documentation détaillée. Ajouter une entrée
par résultat utile. Si deux sessions divergent, conserver les versions et les conditions des deux tests.
Marquer une conclusion dépassée avec un renvoi vers la nouvelle. Ne jamais déposer de données du jeu,
captures, dumps, logs bruts, secrets, liens de session ou identifiants personnels.

### Modèle à copier

- Date, sujet, branche et commit testé, environnement pertinent.
- Statut parmi signalé, hypothèse, reproduit, corrigé à vérifier, vérifié ou écarté.
- Scénario, résultat attendu, observation et fréquence.
- Changement ou essai infructueux, commande ou test effectué, résultat et référence.
- Incertitude restante et prochain test qui permettrait de trancher.
