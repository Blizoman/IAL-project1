/* ******************************* c206.c *********************************** */
/*  Předmět: Algoritmy (IAL) - FIT VUT v Brně                                 */
/*  Úkol: c206 - Dvousměrně vázaný lineární seznam                            */
/*  Návrh a referenční implementace: Bohuslav Křena, říjen 2001               */
/*  Vytvořil: Martin Tuček, říjen 2004                                        */
/*  Upravil: Kamil Jeřábek, září 2020                                         */
/*           Daniel Dolejška, září 2021                                       */
/*           Daniel Dolejška, září 2022                                       */
/* ************************************************************************** */
/*
** Implementujte abstraktní datový typ dvousměrně vázaný lineární seznam.
** Užitečným obsahem prvku seznamu je hodnota typu int. Seznam bude jako datová
** abstrakce reprezentován proměnnou typu DLList (DL znamená Doubly-Linked
** a slouží pro odlišení jmen konstant, typů a funkcí od jmen u jednosměrně
** vázaného lineárního seznamu). Definici konstant a typů naleznete
** v hlavičkovém souboru c206.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ obousměrně
** vázaný lineární seznam:
**
**      DLL_Init ........... inicializace seznamu před prvním použitím,
**      DLL_Dispose ........ zrušení všech prvků seznamu,
**      DLL_InsertFirst .... vložení prvku na začátek seznamu,
**      DLL_InsertLast ..... vložení prvku na konec seznamu,
**      DLL_First .......... nastavení aktivity na první prvek,
**      DLL_Last ........... nastavení aktivity na poslední prvek,
**      DLL_GetFirst ....... vrací hodnotu prvního prvku,
**      DLL_GetLast ........ vrací hodnotu posledního prvku,
**      DLL_DeleteFirst .... zruší první prvek seznamu,
**      DLL_DeleteLast ..... zruší poslední prvek seznamu,
**      DLL_DeleteAfter .... ruší prvek za aktivním prvkem,
**      DLL_DeleteBefore ... ruší prvek před aktivním prvkem,
**      DLL_InsertAfter .... vloží nový prvek za aktivní prvek seznamu,
**      DLL_InsertBefore ... vloží nový prvek před aktivní prvek seznamu,
**      DLL_GetValue ....... vrací hodnotu aktivního prvku,
**      DLL_SetValue ....... přepíše obsah aktivního prvku novou hodnotou,
**      DLL_Previous ....... posune aktivitu na předchozí prvek seznamu,
**      DLL_Next ........... posune aktivitu na další prvek seznamu,
**      DLL_IsActive ....... zjišťuje aktivitu seznamu.
**
** Při implementaci jednotlivých funkcí nevolejte žádnou z funkcí
** implementovaných v rámci tohoto příkladu, není-li u funkce explicitně
** uvedeno něco jiného.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam
** předá někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**
** Terminologická poznámka: Jazyk C nepoužívá pojem procedura.
** Proto zde používáme pojem funkce i pro operace, které by byly
** v algoritmickém jazyce Pascalovského typu implemenovány jako procedury
** (v jazyce C procedurám odpovídají funkce vracející typ void).
**
**/

#include "c206.h"

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void DLL_Error(void) {
	printf("*ERROR* The program has performed an illegal operation.\n");
	error_flag = true;
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným seznamem,
 * a proto tuto možnost neošetřujte.
 * Vždy předpokládejte, že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu dvousměrně vázaného seznamu
 */
void DLL_Init( DLList *list ) {
	list->firstElement = NULL;		//Zoznam je prazdny, teda vsetky polozky
	list->lastElement = NULL;		//list->.. su nastavene na NULL
	list->activeElement = NULL;
	list->currentLength = 0;		//Nastavi dlzku zoznamu na 0
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam do stavu, v jakém se nacházel
 * po inicializaci.
 * Rušené prvky seznamu budou korektně uvolněny voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Dispose( DLList *list ) {
	
	DLLElementPtr tmpNode;				//Docasny uzol, prechadzame zoznam dokym 
	while(list->firstElement != NULL){	// obsahuje uzly, vzdy priradime do docasneho
		tmpNode = list->firstElement;	// nas first aby sme ho pri dalsich operaciach
		list->firstElement = list->firstElement->nextElement;// nestratili, first nastavime
		free(tmpNode);					// nastavime na NULL (first,last,active) a dlzku 
	}									// zoznamu na 0 kedze je prazdny
										
	list->activeElement = NULL;			//Nastavime opat ukazovatele a dlzku tak ako
	list->firstElement = NULL;			// to vyzera po zavolani funkcie "DLL_Init()"
	list->lastElement = NULL;
	list->currentLength = 0;
}

/**
 * Vloží nový prvek na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void DLL_InsertFirst( DLList *list, long data ) {
	DLLElementPtr newNode; //Vytvorime novy uzol

	newNode = malloc(sizeof(struct DLLElement)); // Allokujeme velkost uzlu
	if(newNode == NULL){
		DLL_Error();  // Ak sa allokacia nepodarila volame funkciu Error
		return;
	}

	newNode->data = data; 	// Nastavenie data pre novy uzol
	list->currentLength++;  // Zvysime pocitadlo

	if(list->currentLength == 1){ 
		newNode->previousElement = NULL;// Previous neexistuje ked mame novy first
		newNode->nextElement = NULL; 	// Ak je dlzka zoznamu 1, nemame iny prvok
		list->firstElement = newNode; 	// Nastavime teda last aj first ako nas
		list->lastElement = newNode; 	// prvy a jediny prvok "newNode"
	}
	else{
		newNode->nextElement = list->firstElement; //Ako nasledovnik bude povodny first
		newNode->previousElement = NULL; //Predchodca neexistuje
		list->firstElement->previousElement = newNode; //Previous element povodneho first
		list->firstElement = newNode;  	// nastavime na aktualny node, potom first element 
										// mozme prehlasit ako firstElement listu
	}
}

/**
 * Vloží nový prvek na konec seznamu list (symetrická operace k DLL_InsertFirst).
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na konec seznamu
 */
void DLL_InsertLast( DLList *list, long data ) {
	DLLElementPtr newNode;
	newNode = malloc(sizeof(struct DLLElement)); //Vytvorime novu polozku zoznamu,
	if(newNode == NULL){	//overime uspesnost allokacie, nastavime data a zvysime
		DLL_Error();		// velkost zoznamu
		return;
	}
	newNode->data = data;
	list->currentLength++;

	if(list->currentLength == 1){	//Ak sa nachadza v zozname prave iba nas novy prvok
		newNode->nextElement = NULL;//rovno mu nastavime next aj previous na NULL a 
		newNode->previousElement = NULL; //stane sa tak first aj last elementom
		list->firstElement = newNode;
		list->lastElement = newNode;
	}	
	else{				// Ak nie je jediny, tak jeho predchodca bude aktualny last,
		newNode->previousElement = list->lastElement;// nalsedovnik new bude NULL,
		newNode->nextElement = NULL; //nasledovnik povodneho last bude ukazovat na new
		list->lastElement->nextElement = newNode;// a samotny new sa stane last
		list->lastElement = newNode;
	}

}

/**
 * Nastaví první prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_First( DLList *list ) {
	list->activeElement = list->firstElement; //Nastavi aktivnu polozku ako prvu
}

/**
 * Nastaví poslední prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Last( DLList *list ) {
	list->activeElement = list->lastElement; //Nastavi poslednu polozku ako aktivnu
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetFirst( DLList *list, long *dataPtr ) {
	if(list->firstElement == NULL){		//Ak first element neexistuje volam funckiu
		DLL_Error();					// error inak priradim data prveho node do 
		return;							// ukazatela "dataPtr"
	}
	*dataPtr = list->firstElement->data;
	
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu posledního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetLast( DLList *list, long *dataPtr ) {
	if(list->lastElement == NULL){		//Ak last element neexistuje volam funkciu
		DLL_Error();					// error inak priradim data posledneho node
		return;							// do ukazatela "dataPtr"
	}
	*dataPtr = list->lastElement->data;
}

/**
 * Zruší první prvek seznamu list.
 * Pokud byl první prvek aktivní, aktivita se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteFirst( DLList *list ) {
	if(list->currentLength > 0){
		DLLElementPtr tmpNode; 	//Docasny uzol kde naklonujeme firstNode
		tmpNode = list->firstElement; //nastavime first na nasledovnika
		list->firstElement = list->firstElement->nextElement;
		if(list->firstElement != NULL){
			list->firstElement->previousElement = NULL; //predchodca neexistuje
		}
		if(tmpNode == list->activeElement){
			list->activeElement = NULL; // Ak bol first aj active tak nastavit
		}								//aktivny na NULL
		free(tmpNode); 					// Uvolnime docasny uzol a znizime
		list->currentLength--; 			//pocitadlo
		if (list->currentLength == 0) { // Ak sa dostaneme na stav kedy je zoznam
    		list->firstElement = NULL;	//prazdny, nastavime prvy aj posledny 
    		list->lastElement = NULL;	//prvok na NULL
		}
	}
}

/**
 * Zruší poslední prvek seznamu list.
 * Pokud byl poslední prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteLast( DLList *list ) {
	if(list->currentLength > 0){
		DLLElementPtr tmpNode;			//Vytvorime docasny uzol, vlozime donho posledny
		tmpNode = list->lastElement;	// uzol, ukazatel na novy posledny uzol bude
		list->lastElement = list->lastElement->previousElement;	// jeho predchodca
		if(list->lastElement != NULL){	// Naslednik neexistuje
			list->lastElement->nextElement = NULL;
		}
		if(tmpNode == list->activeElement){ //Ak bol posledny aktivny tak aktivitu
			list->activeElement = NULL;	//stracame, uvolnime docasny uzol znizime
		}								//dlzku listu a ak sme sa dostali do stavu
		free(tmpNode);					//kedy je zoznam prazdny, nastavime first
		list->currentLength--;			//aj last na NULL
		if (list->currentLength == 0) {
    		list->firstElement = NULL;
    		list->lastElement = NULL;
		}
	}
}

/**
 * Zruší prvek seznamu list za aktivním prvkem.
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * posledním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteAfter(DLList *list) {
    if(list->activeElement != NULL && list->activeElement->nextElement != NULL) {
        DLLElementPtr tmpNode = list->activeElement->nextElement;	//Ak je zoznam aktivny
														// a ma za sebou iny uzol, ulozime 
        list->activeElement->nextElement = tmpNode->nextElement; //ako nextElement pre active	
        if(tmpNode->nextElement != NULL)	{			// bude o 2 dalej, skontrolujeme ci 
			tmpNode->nextElement->previousElement = list->activeElement;// existuje a prepojime
		}												// ukazovatele na aktivny opat
        else{											//Ak vsak dalsi uzol neexistuje, aktivny
			list->lastElement = list->activeElement;	// uzol sa stava poslednym, uvolnime 
		}												// docasny a znizime velkost listu
        free(tmpNode);
        list->currentLength--;
    }
}

/**
 * Zruší prvek před aktivním prvkem seznamu list .
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * prvním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteBefore(DLList *list) {
    if(list->activeElement != NULL && list->activeElement->previousElement != NULL) {
        DLLElementPtr tmpNode = list->activeElement->previousElement;	//Ak je zoznam aktivny
														// a ma pred sebou iny uzol, ulozime 
        list->activeElement->previousElement = tmpNode->previousElement; // ho ako prevElement
        if(tmpNode->previousElement != NULL)	// skontrolujeme ci existuje, ak ano jeho ukazatel
            tmpNode->previousElement->nextElement = list->activeElement;// nasledovnika bude 
        else									// aktivny uzol, ak neexistuje tak v tom pripade
            list->firstElement = list->activeElement; // sa aktivny prvok stava prvym, uvolnime
        free(tmpNode);							// docasny uzol a znizime velkost listu
        list->currentLength--;
    }
}

/**
 * Vloží prvek za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void DLL_InsertAfter( DLList *list, long data ) {
	if(list->activeElement != NULL){		//Ak aktivny prvok existuje, vytvorime novy
		DLLElementPtr newNode;				// uzol, overime ci allokacia nezlyhala, 
		newNode = malloc(sizeof(struct DLLElement)); 
		if(newNode == NULL){
			DLL_Error();
			return;
		}
		newNode->data = data;				//Ak prebehla uspesne, nastavime data noveho
		if(list->activeElement->nextElement != NULL){	// uzlu a zistime ci za aktivnym
											// prvkom je este iny, v pripade ze je prepojime
			newNode->nextElement = list->activeElement->nextElement;// ukazatel naslednika 
			list->activeElement->nextElement->previousElement = newNode; //	noveho uzlu na 
			list->activeElement->nextElement = newNode;	//	naslednika aktivneho uzlu, upravime
			newNode->previousElement = list->activeElement;	// ukazatel predchodcu povodneho uzlu
		}									// na nas novy uzol nasledne aj naslednika aktivneho
		else{								// a ako posledny aj ukazatel predchodcu noveho uzlu 
			newNode->nextElement = NULL;	// na aktivny prvok, podobne aj pri situacii kedy bol 
			list->activeElement->nextElement = newNode;	// aktivny prvok posledny, na konci zvysime
			newNode->previousElement = list->activeElement;	// pocitadlo dlzky listu
			list->lastElement = newNode;
		}
		list->currentLength++;
	}
}

/**
 * Vloží prvek před aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu před právě aktivní prvek
 */
void DLL_InsertBefore( DLList *list, long data ) {
	if(list->activeElement != NULL){//Podobne ako pri InsertAfter kontrola aktivity,
		DLLElementPtr newNode;		// allokacia pamate pre novy uzol, overenie allokacie
		newNode = malloc(sizeof(struct DLLElement)); // a priradenie dat novemu uzlu.
		if(newNode == NULL){		
			DLL_Error();			
			return;					
		}							//Opat dve situacie, bud bol aktivny prvok prvy bez
		newNode->data = data;		// predchodcu alebo mal este svojho predchodcu
		if(list->activeElement != list->firstElement){// AK nieje prvy, tak naslednik new
			newNode->nextElement = list->activeElement;	// ukazuje na aktivny, predchodca
			newNode->previousElement = list->activeElement->previousElement; //new ukazuje
			list->activeElement->previousElement->nextElement = newNode; //na predchodcu 
			list->activeElement->previousElement = newNode;//aktivneho, a zase naopak 
		}							// predchodca aktivneho bude new a naslednik povodneho
		else{						// bude taktiez new
			list->activeElement->previousElement = newNode; //Ak bol aktivny zaroven first,
			newNode->nextElement = list->activeElement;	//tak previous aktivneho sa stane new
			newNode->previousElement = NULL;// next noveho bude aktivny, predchodca noveho je 
			list->firstElement = newNode;// NULL (lebo je prvy a nema nikhoo pred sebou)
		}
		list->currentLength++; 		//Inkrementujeme pocitadlo velkosti listu
	}
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, volá funkci DLL_Error ().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetValue( DLList *list, long *dataPtr ) {
	if(list->activeElement != NULL){		 //Ak je zoznam aktivny, data aktivneho 
		*dataPtr = list->activeElement->data;// vlozi do ukazatela dataPtr inak
	}			
	else{									 // vola funkciu DLL_Error() a konci
		DLL_Error();
		return;
	}
}

/**
 * Přepíše obsah aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, nedělá nic.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void DLL_SetValue( DLList *list, long data ) {
	if(list->activeElement != NULL){		
		list->activeElement->data = data;	//Ak nie je prazdny, data aktivneho 
	}										// elementu nastavi na dane data
}

/**
 * Posune aktivitu na následující prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na posledním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Next( DLList *list ) {
	if(list->activeElement != NULL){    //Overenie aktivity, ak je last, aktivita
		if(list->activeElement == list->lastElement){// sa strati inak prevedie
			list->activeElement = NULL;	// aktivitu na nasledovnika
		}
		else{
			list->activeElement = list->activeElement->nextElement;
		}
	}
}


/**
 * Posune aktivitu na předchozí prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na prvním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Previous( DLList *list ) {     //Podobne ako pri DLL_Next, overime aktivitu,
	if(list->activeElement != NULL){	// skontorlujeme ci ma predchodcu, ak nie 
		if(list->activeElement == list->firstElement){// aktivita sa strati inak
			list->activeElement = NULL;	// je aktivita posunuta na predchodcu
		}
		else{
			list->activeElement = list->activeElement->previousElement;
		}
	}
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 *
 * @returns Nenulovou hodnotu v případě aktivity prvku seznamu, jinak nulu
 */
bool DLL_IsActive( DLList *list ) {
	return (list->activeElement != NULL); //Ak je aktivny, podmienka je pravdiva,
}										  // vrati nenulovu hodnotu

/* Konec c206.c */
