# Chocolatine

Pipeline d'intégration continue (GitHub Actions) pour l'[Infinite Calc](infinite-calc/README.md) :
le code est vérifié à chaque push, puis poussé vers un dépôt miroir s'il est prêt pour la production.

Le workflow est dans [`.github/workflows/chocolatine.yml`](.github/workflows/chocolatine.yml).

## Le pipeline

```
push ──┬── cli : build ─ tests ─ coverage ─ lint ──┐
       │                                           ├── mirror (si tout est vert)
       └── gui : npm ci ─ build ─ tests ─ lint ────┘
```

| Job | Ce qu'il vérifie | Commandes |
| --- | --- | --- |
| `cli` | La version C compile, passe ses tests et `clang-tidy` | `make`, `make tests_run`, `make coverage`, `make lint` |
| `gui` | La version web compile, passe ses tests et ESLint | `npm ci`, `npm run build`, `npm run coverage`, `npm run lint -- --max-warnings 0` |
| `mirror` | Pousse la branche validée sur le miroir | `yesolutions/mirror-action` |

Déclencheurs : `push` (toutes les branches), `pull_request` et `workflow_dispatch` (bouton *Run workflow*).
Le miroir n'est mis à jour que sur un `push`.

## Mise en place

1. Deux dépôts privés : la source (celui-ci) et le miroir (vide).
2. Une paire de clés SSH dédiée, sans passphrase :
   ```sh
   ssh-keygen -t ed25519 -N "" -C "chocolatine-mirror" -f mirror_key
   ```
3. Sur le **miroir** : *Settings → Deploy keys → Add deploy key*, coller `mirror_key.pub`, cocher **Allow write access**.
4. Sur la **source** :
   - *Settings → Secrets and variables → Actions → Secrets* : `GIT_SSH_PRIVATE_KEY` = contenu de `mirror_key`.
   - *Settings → Secrets and variables → Actions → Variables* : `MIRROR_URL` = `git@github.com:<user>/<miroir>.git`.
5. Supprimer `mirror_key` et `mirror_key.pub` de la machine (ne jamais les commiter).

## Choix techniques

- **Un job par version (`cli`, `gui`)** : les deux tournent en parallèle, et on voit tout de suite laquelle casse.
- **Toutes les vérifications tournent, même après un échec** (`if: !cancelled()`) : un seul run montre à la fois l'erreur de compilation, les tests et le lint. Le job reste rouge si une étape échoue.
- **`ubuntu-24.04` plutôt que `ubuntu-latest`** : l'environnement ne change pas sous nos pieds quand GitHub met à jour `latest`.
- **Conteneur `node:24`** pour la GUI : le README demande Node 24 et `actions/setup-node` est interdit. L'image officielle donne la bonne version sans action externe.
- **`npm ci`** (et pas `npm install`) : installe exactement le `package-lock.json`, échoue s'il n'est pas à jour.
- **Cache npm** (`actions/cache`) sur `~/.npm`, clé = hash du `package-lock.json` : installations plus rapides, invalidées dès que les dépendances changent.
- **`--max-warnings 0`** sur ESLint : sinon un warning passe en vert. `clang-tidy` fait déjà la même chose (`WarningsAsErrors: '*'`).
- **`permissions: contents: read`** : le token GitHub du workflow ne peut rien modifier.
- **`concurrency`** : un nouveau push sur la même branche annule le run précédent.
- **`timeout-minutes`** : un job bloqué ne consomme pas 6 h de minutes.
- **Actions épinglées** (`checkout@v7`, `cache@v6`, `mirror-action@v0.7.0`) : pas de `@master` qui peut changer sans prévenir.
- **Miroir :**
  - `needs: [cli, gui]` : il ne part que si les deux jobs sont verts.
  - `vars.MIRROR_URL != ''` : le miroir contient aussi ce workflow, mais pas la variable, donc il ne tente pas de se pousser lui-même.
  - Clé SSH en **secret**, deploy key limitée au seul dépôt miroir.
  - `GIT_SSH_KNOWN_HOSTS` avec la clé publique de github.com au lieu de `GIT_SSH_NO_VERIFY_HOST: true` (qui accepte n'importe quel serveur).
  - `PUSH_ALL_REFS: false` : seule la branche validée est poussée, pas les autres branches ou tags non vérifiés.

## Scénarios de démo

| Scénario | Résultat attendu |
| --- | --- |
| Le CLI ne compile pas | `cli` rouge à l'étape *Build*, `mirror` ignoré |
| Un test web échoue | `gui` rouge à l'étape *Run unit tests*, `mirror` ignoré |
| Un problème de lint (C ou TS) | étape *Lint* rouge, `mirror` ignoré |
| Une `package-lock.json` désynchronisée | `gui` rouge à *Install dependencies* |
| Tout va bien | `cli` et `gui` verts, `mirror` pousse la branche |
| Pull request | `cli` et `gui` tournent, `mirror` ignoré |
| Push sur le dépôt miroir | `cli` et `gui` tournent, `mirror` ignoré |
