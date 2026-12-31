<p align="center"><img src="res/app.png" width="128" alt="Icône de Mousiggler"></p>

<h1 align="center">Mousiggler</h1>

Mousiggler est un petit utilitaire Windows qui garde l'ordinateur éveillé. Quand la souris reste
immobile, il déplace légèrement le curseur : Windows ne se met pas en veille et ne verrouille pas
l'écran pendant une lecture, une présentation, un long téléchargement ou une compilation.
Dès que vous reprenez la souris, il s'efface et vous laisse la main.

Mousiggler existe en trois éditions, qui portent le même numéro de version :

| | Édition portable | Édition installée | Édition Microsoft Store |
|---|---|---|---|
| Paquet | `Mousiggler_Portable_vX.Y.Z.zip` (contient `Mousiggler.exe`) | `Mousiggler_Installer_vX.Y.Z.zip` (contient `Mousiggler_Setup_vX.Y.Z.exe`) | Microsoft Store (paquet MSIX signé par Microsoft) |
| Installation | aucune : double-clic sur l'exe | pour l'utilisateur courant, dans `%LOCALAPPDATA%\Programs\Mousiggler`, sans droits administrateur | depuis le Microsoft Store |
| Réglages | perdus à la fermeture ; rien n'est écrit sur le PC (ni fichier, ni registre) | mémorisés dans `%APPDATA%\Mousiggler\Mousiggler.ini`, langue comprise | mémorisés localement, langue comprise |
| Démarrer avec Windows | non | case à cocher dans l'installeur et dans Configuration (décochée par défaut) | Paramètres Windows > Applications > Démarrage (désactivé par défaut) |
| Fenêtre MOUSIGGLER au lancement | à chaque lancement | au premier lancement, puis seulement si « Afficher la fenêtre d'accueil au lancement » est cochée | comme l'édition installée |
| Raccourcis | — | menu Démarrer ; bureau en option (décoché par défaut) | menu Démarrer |
| Désinstallation | supprimer l'exe | « Applications installées » de Windows ; retire aussi les réglages et le démarrage automatique | « Applications installées » de Windows |

Points communs : aucun droit administrateur, aucun paramètre à passer. L'édition Microsoft Store
n'affiche pas l'entrée de menu Ko-fi, et elle est signée par Microsoft : aucune alerte SmartScreen.
- Interface en 5 langues : anglais (langue par défaut), français, espagnol, italien et allemand.

## Téléchargement

La dernière version se trouve dans les [Releases du dépôt](https://github.com/jihemezes/tools/releases?q=mousiggler) :

- **portable** : téléchargez `Mousiggler_Portable_vX.Y.Z.zip`, décompressez-le, puis double-cliquez sur `Mousiggler.exe` ;
- **installée** : téléchargez `Mousiggler_Installer_vX.Y.Z.zip`, décompressez-le, puis lancez `Mousiggler_Setup_vX.Y.Z.exe`. L'installeur propose les 5 langues ;
  la langue choisie devient celle de l'application.

## Lancement

Au lancement, une fenêtre **MOUSIGGLER** (en anglais par défaut) confirme que l'application démarre et résume son
fonctionnement :

- **OK** : Mousiggler se place dans la zone de notification, près de l'horloge, et commence à veiller ;
- **Cancel** (Annuler) : Mousiggler se ferme sans rien faire.

## Utilisation

Cliquez (clic gauche ou droit) sur l'icône ronde de la zone de notification. Les libellés
ci-dessous sont en français ; ils suivent la langue choisie dans la configuration.

| Menu | Effet |
|---|---|
| Pause / Reprendre | Suspend ou relance la surveillance. L'icône devient grise pendant la pause. |
| Configuration… | Ouvre la fenêtre de configuration. |
| À propos… | Version, crédits et rappel du fonctionnement. |
| Me soutenir sur Ko-fi | Ouvre https://ko-fi.com/jihemezes dans le navigateur. |
| Stop (quitter) | Ferme Mousiggler. |

Survolez l'icône pour voir l'état : en attente (avec le compte à rebours), mouvements en cours ou en pause.

## Fonctionnement

1. Mousiggler surveille la souris, et le clavier si l'option est cochée.
2. Après la durée d'inactivité configurée, il déplace le curseur dans une petite zone carrée
   centrée sur sa position.
3. Dès que vous touchez la souris (ou le clavier, si l'option est cochée), les mouvements s'arrêtent.

Les mouvements sont envoyés comme de vraies entrées souris (`SendInput`), ce qui remet à zéro
le compteur d'inactivité de Windows. En complément, l'option
« Empêcher aussi la mise en veille via Windows » appelle `SetThreadExecutionState`.

## Configuration

| Réglage | Valeur par défaut | Plage |
|---|---|---|
| Langue (tout en haut de la fenêtre) | English | English, Français, Español, Italiano, Deutsch |
| Démarrer les mouvements après | 10 s d'inactivité | 5 à 86 400 s |
| Taille de la zone (côté du carré) | 20 px | 2 à 500 px |
| Vitesse | 5 (moyenne, 25 px/s) | 1 (lente) à 10 (rapide) |
| Type de mouvement | Aléatoire | Vertical + horizontal, Horizontal, Vertical, Aléatoire |
| Empêcher aussi la mise en veille via Windows | coché | |
| Considérer le clavier comme une activité | coché | |

L'édition installée ajoute deux cases : « Lancer Mousiggler au démarrage de Windows » (décochée par défaut)
et « Afficher la fenêtre d'accueil au lancement » (décochée par défaut).

Le changement de langue s'applique tout de suite à la fenêtre, pour aperçu ; il est validé par OK
et annulé par Annuler. Les valeurs par défaut sont intégrées dans l'exe. Dans l'édition portable,
ce que vous changez vaut jusqu'à la fermeture de Mousiggler ; au lancement suivant, les valeurs
par défaut reviennent. Dans l'édition installée, les réglages sont enregistrés.

## Ligne de commande (facultatif)

Un double-clic suffit. Pour des tests, on peut toutefois passer des paramètres :

```
Mousiggler.exe /idle 30 /amp 10 /speed 7 /type hv /lang fr /pause
```

`/type` accepte `hv`, `h`, `v` ou `random`. `/lang` accepte `en`, `fr`, `es`, `it` ou `de`. Tout argument inconnu affiche l'aide.

## Premier lancement sur un PC

Les exe ne sont pas signés : Windows SmartScreen peut afficher « Windows a protégé votre ordinateur ».
Cliquez sur « Informations complémentaires », puis « Exécuter quand même ».

## Traductions

Tous les textes de l'interface sont dans `src/lang.h`, une colonne par langue.

## Compilation

Depuis Linux (ou WSL) avec MinGW-w64 :

```
sudo apt install gcc-mingw-w64-x86-64
./build.sh   # produit build/portable/Mousiggler.exe et build/installed/Mousiggler.exe
```

Les trois éditions viennent du même code : l'édition installée est compilée avec `-DMOUSIGGLER_INSTALLED`,
l'édition Store avec `-DMOUSIGGLER_STORE`. Le paquet MSIX (`store/AppxManifest.xml` et `store/Assets`)
est construit par le workflow avec `makeappx` (Windows SDK) ; il n'est pas signé, le Store s'en charge.

L'installeur se construit sous Windows avec [Inno Setup 6](https://jrsoftware.org/isinfo.php),
après `build.sh` :

```
ISCC.exe /DAppVersion=X.Y.Z installer\mousiggler.iss   # produit build\Mousiggler_Setup_vX.Y.Z.exe
```

Les icônes sont découpées dans `res/source-icons.png` par `tools/make_icons.py` (Python + Pillow) :

```
python3 tools/make_icons.py res/source-icons.png res
```

## Publier une nouvelle version

1. Mettre à jour `APP_VERSION_STR`, `APP_VERSION_W` et `APP_VERSION_RC` dans `src/resource.h`,
   la version dans `src/app.manifest`, et ajouter une section `## X.Y.Z` dans `CHANGELOG.md`.
2. Fusionner ces changements sur `main`.
3. Dans l'onglet **Actions** du dépôt, ouvrir « Mousiggler release » et cliquer sur **Run workflow**
   (ou pousser un tag `mousiggler-vX.Y.Z`).

Le workflow compile les deux éditions, crée `Mousiggler_Portable_vX.Y.Z.zip` et `Mousiggler_Installer_vX.Y.Z.zip`, et publie la Release
`mousiggler-vX.Y.Z` avec la section correspondante du CHANGELOG comme notes de version.
Sur une pull request, il compile seulement, pour vérifier que tout se construit.

## Confidentialité

Mousiggler ne collecte et ne transmet aucune donnée : voir la [politique de confidentialité](PRIVACY.md).

## Licence

Mousiggler est un logiciel libre, distribué sous licence
[GNU GPL v3](LICENSE) (« GPL-3.0-or-later ») : il est gratuit, chacun peut l'utiliser,
l'étudier, le modifier et le redistribuer, à condition que les versions redistribuées
restent sous la même licence, avec leur code source. Il est fourni sans aucune garantie.

## Signature du code

Voir la [politique de signature du code (Code signing policy)](CODE_SIGNING_POLICY.md).

## Crédits

Mousiggler est créé par Jean-Michel EZES.

Soutenir l'auteur : https://ko-fi.com/jihemezes
