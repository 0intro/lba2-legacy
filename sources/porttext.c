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
 * and the voices', 3 None, 10 Advanced options, 11 and 12 the camera's
 * centring and 13 and 14 Fullscreen display.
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
	[1*27 + 0] = "Choix de la langue",
	[1*27 + 1] = "Textes : %s",
	[1*27 + 2] = "Voix :   %s",
	[1*27 + 3] = "Aucune",
	[1*27 + 10] = "Options avanc\202es",
	[1*27 + 11] = "Centrage cam\202ra manuel",
	[1*27 + 12] = "Centrage cam\202ra auto",
	[1*27 + 13] = "Affichage plein \202cran: ON",
	[1*27 + 14] = "Affichage plein \202cran: OFF",
	[2*27 + 0] = "Sprachauswahl",
	[2*27 + 1] = "Texte:   %s",
	[2*27 + 2] = "Stimmen: %s",
	[2*27 + 3] = "Keiner",
	[2*27 + 10] = "Vorgeschlagene optionen",
	[2*27 + 11] = "Manuelle kamerazentrierung",
	[2*27 + 12] = "Automatische kamerazentrierung",
	[2*27 + 13] = "Vollbildanzeige: ON",
	[2*27 + 14] = "Vollbildanzeige: OFF",
	[3*27 + 0] = "Elige lengua",
	[3*27 + 1] = "Textos: %s",
	[3*27 + 2] = "Voces:  %s",
	[3*27 + 3] = "Ninguno",
	[3*27 + 10] = "Opciones avanzadas",
	[3*27 + 11] = "Centrado manual de la c\240mara",
	[3*27 + 12] = "Centrado auto de la c\240mara",
	[3*27 + 13] = "Pantalla completa: ON",
	[3*27 + 14] = "Pantalla completa: OFF",
	[4*27 + 0] = "Scegli la lingua",
	[4*27 + 1] = "Testi: %s",
	[4*27 + 2] = "Voci:  %s",
	[4*27 + 3] = "Nessuno",
	[4*27 + 10] = "Opzioni avanzate",
	[4*27 + 11] = "Centratura manuale della fotocamera",
	[4*27 + 12] = "Centratura auto della fotocamera",
	[4*27 + 13] = "A schermo intero: ON",
	[4*27 + 14] = "A schermo intero: OFF",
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
};

/*
 * GetPortText is TLBA2C.exe 0x461070 GetClassicText: text num, its
 * 0x1000 cleared, in the game's language.
 */
char*
GetPortText(S32 num)
{
	return TabPortText[(num & ~0x1000) + Language*27];
}
