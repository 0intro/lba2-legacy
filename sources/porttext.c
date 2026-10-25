#include "c_extern.h"

/*
 * FEATURE: the texts the port's features take from the Classic, in the
 * game's language: those of its option pages, numbered as the Classic
 * numbers its own texts, from 0x1000 past the dialogues'. Taken from
 * the Classic 3.2.4.
 */

/*
 * TabPortText holds texts of TLBA2C.exe's table at 0x855468, 27 a
 * language in Language's order, their bytes the Classic's: 0 Choose
 * language, 1 and 2 the language page's entries, the texts' language
 * and the voices', 3 None, 5 Controls, 6 and 7 its two pages, 8 and 9
 * their status lines, 10 Advanced options, 11 and 12 the camera's
 * centring, 13 and 14 Fullscreen display, 20 to 22 the names of inputs
 * 36 to 38 and 23 a system key's refusal.
 */
static char *TabPortText[6*27] = {
	[0*27 + 0] = "Choose language",
	[0*27 + 1] = "Texts:  %s",
	[0*27 + 2] = "Voices: %s",
	[0*27 + 3] = "None",
	[0*27 + 10] = "Advanced options",
	[0*27 + 11] = "Manual camera centering",
	[0*27 + 12] = "Auto camera centering",
	[0*27 + 13] = "Fullscreen display: ON",
	[0*27 + 14] = "Fullscreen display: OFF",
	[0*27 + 5] = "Controls",
	[0*27 + 6] = "Keyboard controls",
	[0*27 + 7] = "Gamepad controls",
	[0*27 + 8] = "<ESC> Exit, <ENTER> Select a key, <DEL> Clear Input",
	[0*27 + 9] = "<ACTION RIGHT> Exit, <ACTION DOWN> Select a key, <ACTION LEFT> Clear Input",
	[0*27 + 20] = "Previous behavior",
	[0*27 + 21] = "Next behavior",
	[0*27 + 22] = "Delete savegame or input",
	[0*27 + 23] = "This system key can't be changed",
	[1*27 + 0] = "Choix de la langue",
	[1*27 + 1] = "Textes : %s",
	[1*27 + 2] = "Voix :   %s",
	[1*27 + 3] = "Aucune",
	[1*27 + 10] = "Options avanc\202es",
	[1*27 + 11] = "Centrage cam\202ra manuel",
	[1*27 + 12] = "Centrage cam\202ra auto",
	[1*27 + 13] = "Affichage plein \202cran: ON",
	[1*27 + 14] = "Affichage plein \202cran: OFF",
	[1*27 + 5] = "Contr\223les",
	[1*27 + 6] = "Contr\223les clavier",
	[1*27 + 7] = "Contr\223les gamepad",
	[1*27 + 8] = "<ESC> Quitter, <ENTER> Modifier, <DEL> Supprimer",
	[1*27 + 9] = "<ACTION RIGHT> Quitter, <ACTION DOWN> Modifier, <ACTION LEFT> Supprimer",
	[1*27 + 20] = "Comportement pr\202c\202dent",
	[1*27 + 21] = "Comportement suivant",
	[1*27 + 22] = "Supprimer une partie ou un contr\223le",
	[1*27 + 23] = "Cette touche syst\212me ne peut pas \210tre modifi\202e",
	[2*27 + 0] = "Sprachauswahl",
	[2*27 + 1] = "Texte:   %s",
	[2*27 + 2] = "Stimmen: %s",
	[2*27 + 3] = "Keiner",
	[2*27 + 10] = "Vorgeschlagene optionen",
	[2*27 + 11] = "Manuelle kamerazentrierung",
	[2*27 + 12] = "Automatische kamerazentrierung",
	[2*27 + 13] = "Vollbildanzeige: ON",
	[2*27 + 14] = "Vollbildanzeige: OFF",
	[2*27 + 5] = "Kontrollen",
	[2*27 + 6] = "Tastatursteuerung",
	[2*27 + 7] = "Gamepad-steuerung",
	[2*27 + 8] = "<ESC> Zur\201ck, <ENTER> auszuw\204hlen, <DEL> l\224schen",
	[2*27 + 9] = "<ACTION RIGHT> Zur\201ck, <ACTION DOWN> auszuw\204hlen, <ACTION LEFT> l\224schen",
	[2*27 + 20] = "Vorheriges Verhalten",
	[2*27 + 21] = "N\204chstes Verhalten",
	[2*27 + 22] = "Savegame oder Steuerung l\224schen",
	[2*27 + 23] = "Dieser Systemschl\201ssel kann nicht ge\204ndert werden",
	[3*27 + 0] = "Elige lengua",
	[3*27 + 1] = "Textos: %s",
	[3*27 + 2] = "Voces:  %s",
	[3*27 + 3] = "Ninguno",
	[3*27 + 10] = "Opciones avanzadas",
	[3*27 + 11] = "Centrado manual de la c\240mara",
	[3*27 + 12] = "Centrado auto de la c\240mara",
	[3*27 + 13] = "Pantalla completa: ON",
	[3*27 + 14] = "Pantalla completa: OFF",
	[3*27 + 5] = "Controles",
	[3*27 + 6] = "Controles de teclado",
	[3*27 + 7] = "Controles de gamepad",
	[3*27 + 8] = "<ESC> Salir, <ENTER> Seleccionar, <DEL> Borrar",
	[3*27 + 9] = "<ACTION RIGHT> Salir, <ACTION DOWN> Seleccionar, <ACTION LEFT> Borrar",
	[3*27 + 20] = "Comportamiento previo",
	[3*27 + 21] = "Siguiente comportamiento",
	[3*27 + 22] = "Eliminar partida guardada o control",
	[3*27 + 23] = "Esta clave del sistema no se puede cambiar",
	[4*27 + 0] = "Scegli la lingua",
	[4*27 + 1] = "Testi: %s",
	[4*27 + 2] = "Voci:  %s",
	[4*27 + 3] = "Nessuno",
	[4*27 + 10] = "Opzioni avanzate",
	[4*27 + 11] = "Centratura manuale della fotocamera",
	[4*27 + 12] = "Centratura auto della fotocamera",
	[4*27 + 13] = "A schermo intero: ON",
	[4*27 + 14] = "A schermo intero: OFF",
	[4*27 + 5] = "Controlli",
	[4*27 + 6] = "Controlli da tastiera",
	[4*27 + 7] = "Controlli del gamepad",
	[4*27 + 8] = "<ESC> abbandonare, <ENTER> Scegliere, <DEL> Cancella",
	[4*27 + 9] = "<ACTION RIGHT> abbandonare, <ACTION DOWN> Scegliere, <ACTION LEFT> Cancella",
	[4*27 + 20] = "Comportamento precedente",
	[4*27 + 21] = "Prossimo comportamento",
	[4*27 + 22] = "Elimina il salvataggio o il controllo",
	[4*27 + 23] = "Questa chiave di sistema non pu\225 essere modificata",
	[5*27 + 0] = "Escolha do idioma",
	[5*27 + 1] = "Texto: %s",
	[5*27 + 2] = "Voz:   %s",
	/*
	 * FIXED: the Classic's Portuguese None reads Qualquer, any,
	 * which names the voices off as any. It reads Nenhuma.
	 */
	[5*27 + 3] = "Nenhuma",
	[5*27 + 10] = "Op\207\344es avan\207adas",
	[5*27 + 11] = "Centraliza\207\306o manual da c\203mera",
	[5*27 + 12] = "Centraliza\207\306o auto da c\203mera",
	[5*27 + 13] = "Exibi\207\306o em tela cheia: ON",
	[5*27 + 14] = "Exibi\207\306o em tela cheia: OFF",
	[5*27 + 5] = "Controles",
	[5*27 + 6] = "Controles de teclado",
	[5*27 + 7] = "Controles do gamepad",
	[5*27 + 8] = "<ESC> abandonar, <ENTER> Selecionar, <DEL> Cancelar",
	[5*27 + 9] = "<ACTION RIGHT> abandonar, <ACTION DOWN> Selecionar, <ACTION LEFT> Cancelar",
	[5*27 + 20] = "Comportamento anterior",
	[5*27 + 21] = "Pr\242ximo comportamento",
	[5*27 + 22] = "Excluir jogo salvo ou controle",
	[5*27 + 23] = "Esta chave do sistema n\306o pode ser alterada",
};

enum
{
	Nown = 3,	/* the port's own texts a language */
};

/*
 * FEATURE: the port's own texts, from 0x2000, Nown a language in
 * Language's order and in the bytes of the Classic's: the option menu's
 * switch of the wide screen, Widescreen display ON and OFF, said as the
 * Classic says Fullscreen display, and the Controls page's refusal to
 * clear an input's last key while a gamepad's button is bound to it,
 * said as the Classic names the gamepad. The port's own.
 */
static char *TabOwnText[6*Nown] = {
	[0*Nown + 0] = "Widescreen display: ON",
	[0*Nown + 1] = "Widescreen display: OFF",
	[0*Nown + 2] = "The gamepad's binding needs this key",
	[1*Nown + 0] = "Affichage \202cran large: ON",
	[1*Nown + 1] = "Affichage \202cran large: OFF",
	[1*Nown + 2] = "L'assignation du gamepad a besoin de cette touche",
	[2*Nown + 0] = "Breitbildanzeige: ON",
	[2*Nown + 1] = "Breitbildanzeige: OFF",
	[2*Nown + 2] = "Die Gamepad-Belegung braucht diese Taste",
	[3*Nown + 0] = "Pantalla panor\240mica: ON",
	[3*Nown + 1] = "Pantalla panor\240mica: OFF",
	[3*Nown + 2] = "La asignaci\242n del gamepad necesita esta tecla",
	[4*Nown + 0] = "Schermo panoramico: ON",
	[4*Nown + 1] = "Schermo panoramico: OFF",
	[4*Nown + 2] = "L'assegnazione del gamepad richiede questo tasto",
	[5*Nown + 0] = "Exibi\207\306o em tela larga: ON",
	[5*Nown + 1] = "Exibi\207\306o em tela larga: OFF",
	[5*Nown + 2] = "A atribui\207\306o do gamepad precisa desta tecla",
};

/*
 * GetPortText is TLBA2C.exe 0x461070 GetClassicText: text num, its
 * 0x1000 cleared, in the game's language, or from 0x2000 the port's
 * own.
 */
char*
GetPortText(S32 num)
{
	if (num & 0x2000)
		return TabOwnText[(num & ~0x2000) + Language*Nown];
	return TabPortText[(num & ~0x1000) + Language*27];
}
