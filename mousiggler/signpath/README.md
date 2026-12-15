# Mise en place de la signature SignPath

Ces étapes ne servent qu'une fois la candidature acceptée par la SignPath Foundation.
Tant qu'elles ne sont pas faites, le workflow publie des exe non signés, comme avant.

## Côté SignPath (https://app.signpath.io)

1. Activer l'authentification à deux facteurs sur le compte SignPath.
2. **Trusted build systems** : ajouter le système prédéfini « GitHub.com » et le lier au projet.
3. Installer l'application GitHub **SignPath** et lui donner accès au dépôt.
4. **Projet** : slug `mousiggler` (SignPath peut l'avoir déjà créé).
5. **Artifact configurations** : en créer deux, en collant le contenu des fichiers de ce dossier :
   - slug `exes` : `artifact-configuration-exes.xml` ;
   - slug `setup` : `artifact-configuration-setup.xml`.
6. **Signing policy** : slug `release-signing` (avec le certificat de la SignPath Foundation),
   approbateur : Jean-Michel EZES. Activer si proposé les règles « runners GitHub obligatoires »
   et « pas de relance (re-run) ».
7. Créer un **API token** pour un utilisateur CI (rôle « submitter » sur le projet).

## Côté GitHub (dépôt > Settings > Secrets and variables > Actions)

- Variable `SIGNPATH_ORGANIZATION_ID` : l'identifiant d'organisation SignPath.
- Secret `SIGNPATH_API_TOKEN` : le token créé à l'étape 7.
- Activer l'authentification à deux facteurs sur le compte GitHub.

Si SignPath choisit d'autres slugs que `mousiggler`, `release-signing`, `exes` et `setup`,
les reporter dans `.github/workflows/mousiggler-release.yml`.

## Ensuite

À chaque **Run workflow**, SignPath envoie une demande de signature : il faut l'approuver dans
SignPath (le workflow attend jusqu'à une heure), puis la Release est publiée avec les exe signés.
