# Historique des versions

## 0.6.0 (31/12/2026)
- Nouvelle **édition Microsoft Store** (paquet MSIX `Mousiggler_Store_vX.Y.Z.msix`, signé par Microsoft
  à la publication) : réglages mémorisés, démarrage avec Windows via Paramètres > Applications > Démarrage.
- Licence GNU GPL v3 : fichier LICENSE, mention dans « À propos », dans les propriétés de l'exe
  et page de licence dans l'installeur.
- Politique de confidentialité (`PRIVACY.md`) et politique de signature du code (`CODE_SIGNING_POLICY.md`).
- Textes recentrés sur l'usage anti-veille (mise en veille et verrouillage de l'écran).
- Workflow prêt pour la signature SignPath (inactive tant que SignPath n'est pas configuré).

## 0.5.0 (15/12/2026)
- Nouvelle **édition installée**, à côté de l'édition portable et avec le même numéro de version :
  - installeur `Mousiggler_Setup_vX.Y.Z.exe` (Inno Setup), pour l'utilisateur courant, sans droits administrateur,
    en 5 langues ; la langue choisie devient celle de l'application ;
  - réglages mémorisés dans `%APPDATA%\Mousiggler\Mousiggler.ini` ;
  - option « Lancer Mousiggler au démarrage de Windows », décochée par défaut ;
  - fenêtre d'accueil au premier lancement, puis seulement si l'option est cochée ;
  - raccourci dans le menu Démarrer, raccourci sur le bureau en option ;
  - désinstallation depuis « Applications installées ».
- « À propos » indique l'édition (portable ou installée).
- Paquets aux noms explicites : `Mousiggler_Portable_vX.Y.Z.zip` et `Mousiggler_Installer_vX.Y.Z.zip`.
- Le workflow de release publie les deux paquets, et compile aussi sur les pull requests.

## 0.4.0 (14/12/2026)
- Interface traduite en anglais, français, espagnol, italien et allemand ; l'anglais est la langue par défaut.
- Sélecteur de langue tout en haut de la fenêtre Configuration (aperçu immédiat, validé par OK).
- Paramètre facultatif `/lang` en ligne de commande.
- Crédits de l'auteur dans « À propos ».
- Nouvelle entrée de menu pour soutenir l'auteur sur Ko-fi.

## 0.3.0 (14/12/2026)
- Nouvelles icônes : icône carrée pour l'exe, icône ronde pour la zone de notification
  (grisée pendant la pause).
- Fenêtre « MOUSIGGLER » au lancement, avec explications et boutons OK / Annuler.
- Nouvelles valeurs par défaut : démarrage après 10 s, zone de 20 px, mouvement aléatoire,
  vitesse 5, cases cochées.
- Le menu et la fenêtre « Options » s'appellent désormais « Configuration ».
- Textes d'aide et « À propos » mis à jour.

## 0.2.0 (14/12/2026)
- Application strictement portable : rien n'est écrit sur le PC (ni fichier ini, ni registre).
- Option « Lancer au démarrage de Windows » retirée (elle passait par le registre).
- Les réglages modifiés dans les Options valent jusqu'à la fermeture.

## 0.1.0 (14/12/2026)
- Première version de test : icône de notification, menu Pause / Options / À propos / Stop,
  détection de l'activité, mouvements carré / horizontal / vertical / aléatoire.
