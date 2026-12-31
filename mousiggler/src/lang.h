/*
 * Mousiggler
 * Copyright (C) 2026 Jean-Michel EZES
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Ce programme est un logiciel libre : vous pouvez le redistribuer et/ou le modifier
 * selon les termes de la GNU General Public License publiée par la Free Software
 * Foundation, version 3 de la licence ou (à votre choix) toute version ultérieure.
 * Il est distribué SANS AUCUNE GARANTIE. Voir le fichier LICENSE.
 */
/*
 * Textes de l'interface, en 5 langues. L'anglais est la langue par défaut.
 * Pour ajouter une langue : ajouter une entrée à LANG_*, LANG_CODES, LANG_NAMES
 * et une colonne complète à STRINGS.
 */
#pragma once
#include <wchar.h>

enum { LANG_EN = 0, LANG_FR, LANG_ES, LANG_IT, LANG_DE, LANG_COUNT };

static const wchar_t *LANG_CODES[LANG_COUNT] = { L"en", L"fr", L"es", L"it", L"de" };
static const wchar_t *LANG_NAMES[LANG_COUNT] = {
    L"English", L"Français", L"Español", L"Italiano", L"Deutsch"
};

enum {
    S_MOVE_HV, S_MOVE_H, S_MOVE_V, S_MOVE_RANDOM,
    S_MENU_PAUSE, S_MENU_RESUME, S_MENU_CONFIG, S_MENU_ABOUT, S_MENU_KOFI, S_MENU_STOP,
    S_TIP_PAUSED, S_TIP_MOVING, S_TIP_WAITING,
    S_CFG_TITLE, S_CFG_LANG, S_CFG_IDLE, S_CFG_SECONDS, S_CFG_ZONE, S_CFG_PIXELS,
    S_CFG_SPEED, S_SPEED_SLOW, S_SPEED_MEDIUM, S_SPEED_FAST, S_CFG_TYPE,
    S_CFG_KEEPAWAKE, S_CFG_KEYBOARD, S_CFG_NOTE, S_BTN_OK, S_BTN_CANCEL, S_ERR_IDLE, S_ERR_AMP,
    S_WELCOME, S_ABOUT_TITLE, S_ABOUT, S_ALREADY, S_HELP,
    S_CFG_STARTUP, S_CFG_SHOWWELCOME, S_CFG_NOTE_SAVED,
    S_EDITION_PORTABLE, S_EDITION_INSTALLED, S_ABOUT_PORTABLE, S_ABOUT_INSTALLED,
    S_ABOUT_LICENSE, S_EDITION_STORE, S_CFG_STARTUP_STORE,
    S_COUNT
};

static const wchar_t *STRINGS[S_COUNT][LANG_COUNT] = {
/* S_MOVE_HV */ {
    L"Vertical + horizontal (square)", L"Vertical + horizontal (carré)",
    L"Vertical + horizontal (cuadrado)", L"Verticale + orizzontale (quadrato)",
    L"Vertikal + horizontal (Quadrat)" },
/* S_MOVE_H */ { L"Horizontal", L"Horizontal", L"Horizontal", L"Orizzontale", L"Horizontal" },
/* S_MOVE_V */ { L"Vertical", L"Vertical", L"Vertical", L"Verticale", L"Vertikal" },
/* S_MOVE_RANDOM */ { L"Random", L"Aléatoire", L"Aleatorio", L"Casuale", L"Zufällig" },

/* S_MENU_PAUSE */ { L"Pause", L"Pause", L"Pausa", L"Pausa", L"Pause" },
/* S_MENU_RESUME */ { L"Resume", L"Reprendre", L"Reanudar", L"Riprendi", L"Fortsetzen" },
/* S_MENU_CONFIG */ { L"Settings…", L"Configuration…", L"Configuración…", L"Impostazioni…", L"Einstellungen…" },
/* S_MENU_ABOUT */ { L"About…", L"À propos…", L"Acerca de…", L"Informazioni…", L"Über…" },
/* S_MENU_KOFI */ {
    L"Support me on Ko-fi", L"Me soutenir sur Ko-fi", L"Apóyame en Ko-fi",
    L"Sostienimi su Ko-fi", L"Unterstütze mich auf Ko-fi" },
/* S_MENU_STOP */ { L"Stop (quit)", L"Stop (quitter)", L"Detener (salir)", L"Stop (esci)", L"Stopp (beenden)" },

/* S_TIP_PAUSED */ {
    L"Mousiggler – paused", L"Mousiggler – en pause", L"Mousiggler – en pausa",
    L"Mousiggler – in pausa", L"Mousiggler – pausiert" },
/* S_TIP_MOVING */ {
    L"Mousiggler – moving", L"Mousiggler – mouvements en cours", L"Mousiggler – en movimiento",
    L"Mousiggler – movimento in corso", L"Mousiggler – Bewegung aktiv" },
/* S_TIP_WAITING (%d = secondes restantes) */ {
    L"Mousiggler – waiting\nMoving in %d s without activity",
    L"Mousiggler – en attente\nMouvements dans %d s sans activité",
    L"Mousiggler – en espera\nMovimiento en %d s sin actividad",
    L"Mousiggler – in attesa\nMovimento tra %d s senza attività",
    L"Mousiggler – wartet\nBewegung in %d s ohne Aktivität" },

/* S_CFG_TITLE */ {
    L"Mousiggler - Settings", L"Mousiggler - Configuration", L"Mousiggler - Configuración",
    L"Mousiggler - Impostazioni", L"Mousiggler - Einstellungen" },
/* S_CFG_LANG */ { L"Language", L"Langue", L"Idioma", L"Lingua", L"Sprache" },
/* S_CFG_IDLE */ {
    L"Start moving after", L"Démarrer les mouvements après", L"Empezar a mover tras",
    L"Inizia a muovere dopo", L"Bewegung starten nach" },
/* S_CFG_SECONDS */ {
    L"seconds of inactivity", L"secondes d'inactivité", L"segundos de inactividad",
    L"secondi di inattività", L"Sekunden Inaktivität" },
/* S_CFG_ZONE */ {
    L"Area size (square side)", L"Taille de la zone (côté du carré)", L"Tamaño de la zona (lado del cuadrado)",
    L"Dimensione dell'area (lato del quadrato)", L"Bereichsgröße (Quadratseite)" },
/* S_CFG_PIXELS */ { L"pixels", L"pixels", L"píxeles", L"pixel", L"Pixel" },
/* S_CFG_SPEED */ { L"Speed", L"Vitesse", L"Velocidad", L"Velocità", L"Geschwindigkeit" },
/* S_SPEED_SLOW */ { L"slow", L"lente", L"lenta", L"lenta", L"langsam" },
/* S_SPEED_MEDIUM */ { L"medium", L"moyenne", L"media", L"media", L"mittel" },
/* S_SPEED_FAST */ { L"fast", L"rapide", L"rápida", L"veloce", L"schnell" },
/* S_CFG_TYPE */ { L"Movement type", L"Type de mouvement", L"Tipo de movimiento", L"Tipo di movimento", L"Bewegungsart" },
/* S_CFG_KEEPAWAKE */ {
    L"Also prevent sleep through Windows (recommended)",
    L"Empêcher aussi la mise en veille via Windows (recommandé)",
    L"Impedir también la suspensión mediante Windows (recomendado)",
    L"Impedisci anche la sospensione tramite Windows (consigliato)",
    L"Energiesparmodus zusätzlich über Windows verhindern (empfohlen)" },
/* S_CFG_KEYBOARD */ {
    L"Treat keyboard use as activity", L"Considérer le clavier comme une activité",
    L"Considerar el teclado como actividad", L"Considera la tastiera come attività",
    L"Tastatureingaben als Aktivität werten" },
/* S_CFG_NOTE */ {
    L"These settings last until Mousiggler is closed: nothing is saved on the PC. Defaults come back at the next launch.",
    L"Ces réglages valent jusqu'à la fermeture de Mousiggler : rien n'est enregistré sur le PC. Au prochain lancement, les valeurs par défaut reviennent.",
    L"Estos ajustes duran hasta cerrar Mousiggler: no se guarda nada en el PC. Al siguiente inicio vuelven los valores por defecto.",
    L"Queste impostazioni valgono fino alla chiusura di Mousiggler: nulla viene salvato sul PC. Al prossimo avvio tornano i valori predefiniti.",
    L"Diese Einstellungen gelten bis zum Beenden von Mousiggler: Auf dem PC wird nichts gespeichert. Beim nächsten Start gelten wieder die Standardwerte." },
/* S_BTN_OK */ { L"OK", L"OK", L"Aceptar", L"OK", L"OK" },
/* S_BTN_CANCEL */ { L"Cancel", L"Annuler", L"Cancelar", L"Annulla", L"Abbrechen" },
/* S_ERR_IDLE */ {
    L"The inactivity time must be between 5 and 86400 seconds.",
    L"La durée d'inactivité doit être comprise entre 5 et 86400 secondes.",
    L"El tiempo de inactividad debe estar entre 5 y 86400 segundos.",
    L"Il tempo di inattività deve essere compreso tra 5 e 86400 secondi.",
    L"Die Inaktivitätszeit muss zwischen 5 und 86400 Sekunden liegen." },
/* S_ERR_AMP */ {
    L"The area size must be between 2 and 500 pixels.",
    L"La taille de la zone doit être comprise entre 2 et 500 pixels.",
    L"El tamaño de la zona debe estar entre 2 y 500 píxeles.",
    L"La dimensione dell'area deve essere compresa tra 2 e 500 pixel.",
    L"Die Bereichsgröße muss zwischen 2 und 500 Pixeln liegen." },

/* S_WELCOME (%d = secondes) */ {
    L"Mousiggler will keep watch in the background.\n\n"
    L"When the mouse stays still for %d seconds, it gently moves the pointer so that the computer "
    L"does not go to sleep or lock the screen. Movement stops as soon as you use the mouse again.\n\n"
    L"You will then find it in the notification area, next to the clock: click its icon for "
    L"Pause, Settings, About or Stop.\n\n"
    L"OK to start Mousiggler, Cancel to close it.",

    L"Mousiggler va veiller en arrière-plan.\n\n"
    L"Quand la souris reste immobile %d secondes, il déplace légèrement le curseur "
    L"pour empêcher la mise en veille et le verrouillage de l'écran. "
    L"Les mouvements s'arrêtent dès que vous reprenez la souris.\n\n"
    L"Il se trouve ensuite dans la zone de notification, près de l'horloge : "
    L"cliquez sur son icône pour Pause, Configuration, À propos ou Stop.\n\n"
    L"OK pour lancer Mousiggler, Annuler pour le fermer.",

    L"Mousiggler vigilará en segundo plano.\n\n"
    L"Cuando el ratón queda inmóvil %d segundos, mueve ligeramente el puntero para impedir "
    L"la suspensión y el bloqueo de la pantalla. El movimiento se detiene en cuanto vuelve a usar el ratón.\n\n"
    L"Después lo encontrará en el área de notificación, junto al reloj: haga clic en su icono para "
    L"Pausa, Configuración, Acerca de o Detener.\n\n"
    L"Aceptar para iniciar Mousiggler, Cancelar para cerrarlo.",

    L"Mousiggler resterà attivo in background.\n\n"
    L"Quando il mouse resta fermo per %d secondi, sposta leggermente il puntatore per impedire "
    L"la sospensione e il blocco dello schermo. Il movimento si ferma non appena riprende il mouse.\n\n"
    L"Lo troverà poi nell'area di notifica, accanto all'orologio: clicchi sulla sua icona per "
    L"Pausa, Impostazioni, Informazioni o Stop.\n\n"
    L"OK per avviare Mousiggler, Annulla per chiuderlo.",

    L"Mousiggler wacht im Hintergrund.\n\n"
    L"Bleibt die Maus %d Sekunden lang unbewegt, bewegt es den Mauszeiger leicht, um den Energiesparmodus "
    L"und die Bildschirmsperre zu verhindern. Sobald Sie die Maus wieder benutzen, stoppt die Bewegung.\n\n"
    L"Sie finden es dann im Infobereich neben der Uhr: Klicken Sie auf das Symbol für "
    L"Pause, Einstellungen, Über oder Stopp.\n\n"
    L"OK startet Mousiggler, Abbrechen schließt es." },

/* S_ABOUT_TITLE */ {
    L"About Mousiggler", L"À propos de Mousiggler", L"Acerca de Mousiggler",
    L"Informazioni su Mousiggler", L"Über Mousiggler" },
/* S_ABOUT (%s = version, %s = édition, %s = auteur) */ {
    L"Mousiggler %s (%s)\nCreated by %s\n\n"
    L"Gently moves the pointer when the mouse is idle, so that the computer does not go to sleep or lock the screen.\n"
    L"Movement stops as soon as you use the mouse again.\n\n"
    L"Click the icon in the notification area for Pause, Settings, About, Ko-fi and Stop.\n\n",

    L"Mousiggler %s (%s)\nCréé par %s\n\n"
    L"Fait bouger légèrement le curseur quand la souris n'est plus utilisée, pour empêcher la mise en veille et le verrouillage de l'écran.\n"
    L"Les mouvements s'arrêtent dès que vous reprenez la souris.\n\n"
    L"Clic sur l'icône de la zone de notification : Pause, Configuration, À propos, Ko-fi et Stop.\n\n",

    L"Mousiggler %s (%s)\nCreado por %s\n\n"
    L"Mueve ligeramente el puntero cuando el ratón está inactivo, para impedir la suspensión y el bloqueo de la pantalla.\n"
    L"El movimiento se detiene en cuanto vuelve a usar el ratón.\n\n"
    L"Haga clic en el icono del área de notificación: Pausa, Configuración, Acerca de, Ko-fi y Detener.\n\n",

    L"Mousiggler %s (%s)\nCreato da %s\n\n"
    L"Sposta leggermente il puntatore quando il mouse è inattivo, per impedire la sospensione e il blocco dello schermo.\n"
    L"Il movimento si ferma non appena riprende il mouse.\n\n"
    L"Clicchi sull'icona nell'area di notifica: Pausa, Impostazioni, Informazioni, Ko-fi e Stop.\n\n",

    L"Mousiggler %s (%s)\nErstellt von %s\n\n"
    L"Bewegt den Mauszeiger leicht, wenn die Maus nicht benutzt wird, um den Energiesparmodus und die Bildschirmsperre zu verhindern.\n"
    L"Sobald Sie die Maus wieder benutzen, stoppt die Bewegung.\n\n"
    L"Klicken Sie auf das Symbol im Infobereich: Pause, Einstellungen, Über, Ko-fi und Stopp.\n\n" },

/* S_ALREADY */ {
    L"Mousiggler is already running.\nIts icon is in the notification area.",
    L"Mousiggler est déjà lancé.\nSon icône se trouve dans la zone de notification.",
    L"Mousiggler ya se está ejecutando.\nSu icono está en el área de notificación.",
    L"Mousiggler è già in esecuzione.\nLa sua icona si trova nell'area di notifica.",
    L"Mousiggler läuft bereits.\nDas Symbol befindet sich im Infobereich." },

/* S_HELP */ {
    L"Usage: Mousiggler.exe [options]\n\n"
    L"  /idle N      seconds of inactivity before moving\n"
    L"  /amp N       side of the movement square, in pixels\n"
    L"  /speed N     speed, from 1 (slow) to 10 (fast)\n"
    L"  /type T      hv | h | v | random\n"
    L"  /lang L      en | fr | es | it | de\n"
    L"  /pause       start paused\n\n"
    L"Nothing is saved: settings apply to this run only.",

    L"Utilisation : Mousiggler.exe [options]\n\n"
    L"  /idle N      secondes d'inactivité avant les mouvements\n"
    L"  /amp N       côté du carré de mouvement, en pixels\n"
    L"  /speed N     vitesse, de 1 (lente) à 10 (rapide)\n"
    L"  /type T      hv | h | v | random\n"
    L"  /lang L      en | fr | es | it | de\n"
    L"  /pause       démarre en pause\n\n"
    L"Rien n'est enregistré : les réglages valent pour cette exécution seulement.",

    L"Uso: Mousiggler.exe [opciones]\n\n"
    L"  /idle N      segundos de inactividad antes de mover\n"
    L"  /amp N       lado del cuadrado de movimiento, en píxeles\n"
    L"  /speed N     velocidad, de 1 (lenta) a 10 (rápida)\n"
    L"  /type T      hv | h | v | random\n"
    L"  /lang L      en | fr | es | it | de\n"
    L"  /pause       iniciar en pausa\n\n"
    L"No se guarda nada: los ajustes valen solo para esta ejecución.",

    L"Uso: Mousiggler.exe [opzioni]\n\n"
    L"  /idle N      secondi di inattività prima del movimento\n"
    L"  /amp N       lato del quadrato di movimento, in pixel\n"
    L"  /speed N     velocità, da 1 (lenta) a 10 (veloce)\n"
    L"  /type T      hv | h | v | random\n"
    L"  /lang L      en | fr | es | it | de\n"
    L"  /pause       avvia in pausa\n\n"
    L"Nulla viene salvato: le impostazioni valgono solo per questa esecuzione.",

    L"Verwendung: Mousiggler.exe [Optionen]\n\n"
    L"  /idle N      Sekunden Inaktivität vor der Bewegung\n"
    L"  /amp N       Seite des Bewegungsquadrats, in Pixeln\n"
    L"  /speed N     Geschwindigkeit, von 1 (langsam) bis 10 (schnell)\n"
    L"  /type T      hv | h | v | random\n"
    L"  /lang L      en | fr | es | it | de\n"
    L"  /pause       pausiert starten\n\n"
    L"Es wird nichts gespeichert: Die Einstellungen gelten nur für diese Ausführung." },
/* S_CFG_STARTUP */ {
    L"Start Mousiggler with Windows", L"Lancer Mousiggler au démarrage de Windows",
    L"Iniciar Mousiggler con Windows", L"Avvia Mousiggler all'avvio di Windows",
    L"Mousiggler mit Windows starten" },
/* S_CFG_SHOWWELCOME */ {
    L"Show the welcome window at startup", L"Afficher la fenêtre d'accueil au lancement",
    L"Mostrar la ventana de bienvenida al iniciar", L"Mostra la finestra di benvenuto all'avvio",
    L"Begrüßungsfenster beim Start anzeigen" },
/* S_CFG_NOTE_SAVED */ {
    L"Settings are saved and restored at the next launch.",
    L"Les réglages sont enregistrés et retrouvés au prochain lancement.",
    L"Los ajustes se guardan y se recuperan en el siguiente inicio.",
    L"Le impostazioni vengono salvate e ritrovate al prossimo avvio.",
    L"Die Einstellungen werden gespeichert und beim nächsten Start wiederhergestellt." },
/* S_EDITION_PORTABLE */ {
    L"portable edition", L"édition portable", L"edición portátil", L"edizione portatile", L"portable Edition" },
/* S_EDITION_INSTALLED */ {
    L"installed edition", L"édition installée", L"edición instalada", L"edizione installata", L"installierte Edition" },
/* S_ABOUT_PORTABLE */ {
    L"Portable application: nothing is written on this PC (no file, no registry).\nChanged settings are lost when Mousiggler closes.",
    L"Application portable : rien n'est écrit sur ce PC (ni fichier, ni registre).\nLes réglages modifiés sont perdus à la fermeture.",
    L"Aplicación portátil: no se escribe nada en este PC (ni archivos, ni registro).\nLos ajustes modificados se pierden al cerrar.",
    L"Applicazione portatile: nulla viene scritto su questo PC (né file, né registro).\nLe impostazioni modificate si perdono alla chiusura.",
    L"Portable Anwendung: Auf diesem PC wird nichts geschrieben (keine Datei, keine Registry).\nGeänderte Einstellungen gehen beim Beenden verloren." },
/* S_ABOUT_INSTALLED (%s = fichier de réglages) */ {
    L"Settings are saved in:\n%s",
    L"Les réglages sont enregistrés dans :\n%s",
    L"Los ajustes se guardan en:\n%s",
    L"Le impostazioni sono salvate in:\n%s",
    L"Die Einstellungen werden gespeichert in:\n%s" },
/* S_ABOUT_LICENSE */ {
    L"\n\nFree software under the GNU GPL v3 license, with no warranty.\nSource code: https://github.com/jihemezes/tools",
    L"\n\nLogiciel libre sous licence GNU GPL v3, sans aucune garantie.\nCode source : https://github.com/jihemezes/tools",
    L"\n\nSoftware libre bajo la licencia GNU GPL v3, sin ninguna garantía.\nCódigo fuente: https://github.com/jihemezes/tools",
    L"\n\nSoftware libero con licenza GNU GPL v3, senza alcuna garanzia.\nCodice sorgente: https://github.com/jihemezes/tools",
    L"\n\nFreie Software unter der Lizenz GNU GPL v3, ohne jede Gewährleistung.\nQuellcode: https://github.com/jihemezes/tools" },
/* S_EDITION_STORE */ {
    L"Microsoft Store edition", L"édition Microsoft Store", L"edición Microsoft Store",
    L"edizione Microsoft Store", L"Microsoft Store-Edition" },
/* S_CFG_STARTUP_STORE */ {
    L"To start Mousiggler with Windows: Windows Settings > Apps > Startup.",
    L"Pour lancer Mousiggler avec Windows : Paramètres Windows > Applications > Démarrage.",
    L"Para iniciar Mousiggler con Windows: Configuración de Windows > Aplicaciones > Inicio.",
    L"Per avviare Mousiggler con Windows: Impostazioni di Windows > App > Avvio.",
    L"Mousiggler mit Windows starten: Windows-Einstellungen > Apps > Autostart." },
};
