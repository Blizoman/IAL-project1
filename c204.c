/* ******************************* c204.c *********************************** */
/*  Předmět: Algoritmy (IAL) - FIT VUT v Brně                                 */
/*  Úkol: c204 - Převod infixového výrazu na postfixový (s využitím c202)     */
/*  Referenční implementace: Petr Přikryl, listopad 1994                      */
/*  Přepis do jazyka C: Lukáš Maršík, prosinec 2012                           */
/*  Upravil: Kamil Jeřábek, září 2019                                         */
/*           Daniel Dolejška, září 2021                                       */
/* ************************************************************************** */
/*
** Implementujte proceduru pro převod infixového zápisu matematického výrazu
** do postfixového tvaru. Pro převod využijte zásobník (Stack), který byl
** implementován v rámci příkladu c202. Bez správného vyřešení příkladu c202
** se o řešení tohoto příkladu nepokoušejte.
**
** Implementujte následující funkci:
**
**    infix2postfix ... konverzní funkce pro převod infixového výrazu
**                      na postfixový
**
** Pro lepší přehlednost kódu implementujte následující pomocné funkce:
**    
**    untilLeftPar ... vyprázdnění zásobníku až po levou závorku
**    doOperation .... zpracování operátoru konvertovaného výrazu
**
** Své řešení účelně komentujte.
**
** Terminologická poznámka: Jazyk C nepoužívá pojem procedura.
** Proto zde používáme pojem funkce i pro operace, které by byly
** v algoritmickém jazyce Pascalovského typu implemenovány jako procedury
** (v jazyce C procedurám odpovídají funkce vracející typ void).
**
**/

#include "c204.h"

bool solved;

/**
 * Pomocná funkce untilLeftPar.
 * Slouží k vyprázdnění zásobníku až po levou závorku, přičemž levá závorka bude
 * také odstraněna.
 * Pokud je zásobník prázdný, provádění funkce se ukončí.
 *
 * Operátory odstraňované ze zásobníku postupně vkládejte do výstupního pole
 * znaků postfixExpression.
 * Délka převedeného výrazu a též ukazatel na první volné místo, na které se má
 * zapisovat, představuje parametr postfixExpressionLength.
 *
 * Aby se minimalizoval počet přístupů ke struktuře zásobníku, můžete zde
 * nadeklarovat a používat pomocnou proměnnou typu char.
 *
 * @param stack Ukazatel na inicializovanou strukturu zásobníku
 * @param postfixExpression Znakový řetězec obsahující výsledný postfixový výraz
 * @param postfixExpressionLength Ukazatel na aktuální délku výsledného postfixového výrazu
 */
void untilLeftPar( Stack *stack, char *postfixExpression, unsigned *postfixExpressionLength ) {
	char data;
	if(!Stack_IsEmpty(stack)){ 	//Ak nie je prazdny, ziskame znak z vrcholu a ulozime
		Stack_Top(stack, &data);// ho do premennej "data" a cyklime dokym to nie je

		while(data != '('){ 	// lava zatvorka, data ulozime do pola (podla Expr.Len. na koniec)
			postfixExpression[*postfixExpressionLength] = data; // a zvysime pocitadlo
			(*postfixExpressionLength)++;	
			Stack_Pop(stack); 	//Ked mame oparator ulozeny, vyhodime ho zo zasobniku, a nacitame
			//if(Stack_IsEmpty(stack)){ break; } - ??zasobnik nie je prazdny (podla zadania nemusime kontrolovat)
			Stack_Top(stack, &data); // do data aktualny top (opakujeme dokym nenarazime na "(")
		}
		Stack_Pop(stack); // na konci vyhodime tu lavu zatvorku
	}
}

/**
 * Pomocná funkce doOperation.
 * Zpracuje operátor, který je předán parametrem c po načtení znaku ze
 * vstupního pole znaků.
 *
 * Dle priority předaného operátoru a případně priority operátoru na vrcholu
 * zásobníku rozhodneme o dalším postupu.
 * Délka převedeného výrazu a taktéž ukazatel na první volné místo, do kterého
 * se má zapisovat, představuje parametr postfixExpressionLength, výstupním
 * polem znaků je opět postfixExpression.
 *
 * @param stack Ukazatel na inicializovanou strukturu zásobníku
 * @param c Znak operátoru ve výrazu
 * @param postfixExpression Znakový řetězec obsahující výsledný postfixový výraz
 * @param postfixExpressionLength Ukazatel na aktuální délku výsledného postfixového výrazu
 */
void doOperation( Stack *stack, char c, char *postfixExpression, unsigned *postfixExpressionLength ) {
	if(Stack_IsEmpty(stack)){
		Stack_Push(stack, c); //Ak je zasobnik prazdny, rovno vlozim operator
		return;
	}
	int priority = 0; //Zapiseme si prioritu (2 pre "/" a "*", 1 pre "+" a "-")
	priority = (c == '/' || c == '*') ? 2 : 1;
	
	int stackPriority = 0; //Pomocna premenna pre prioritu v stacku
	char stackElement; 	   //Pomocna premenna pre prvky zo stacku

	while(!Stack_IsEmpty(stack)){ //Ak zasobnik nie je prazdny
		Stack_Top(stack, &stackElement); //Ziskame polozku z vrchu zasobniku

		if(stackElement == '('){ break; } //Ak sa jedna o lavu zatvorku ukoncime vkladanie do vyrazu 

		stackPriority = (stackElement == '/' || stackElement == '*') ? 2 : 1; //Urcime prioritu
		
		if(stackPriority < priority){ break; } //Ak je stack priorita nizsia prerusim cyklus
		//inak je priorita topu vacsia alebo rovna ako priorita c
		postfixExpression[*postfixExpressionLength] = stackElement; //vlozim prvok z TOP do vyrazu
		(*postfixExpressionLength)++; // zvysim pocitadlo a vyhodim ho zo zasobniku
		Stack_Pop(stack);
	}
	Stack_Push(stack, c); //Na konci vlozim 'c' na zasobnik
}

/**
 * Konverzní funkce infix2postfix.
 * Čte infixový výraz ze vstupního řetězce infixExpression a generuje
 * odpovídající postfixový výraz do výstupního řetězce (postup převodu hledejte
 * v přednáškách nebo ve studijní opoře).
 * Paměť pro výstupní řetězec (o velikosti MAX_LEN) je třeba alokovat. Volající
 * funkce, tedy příjemce konvertovaného řetězce, zajistí korektní uvolnění zde
 * alokované paměti.
 *
 * Tvar výrazu:
 * 1. Výraz obsahuje operátory + - * / ve významu sčítání, odčítání,
 *    násobení a dělení. Sčítání má stejnou prioritu jako odčítání,
 *    násobení má stejnou prioritu jako dělení. Priorita násobení je
 *    větší než priorita sčítání. Všechny operátory jsou binární
 *    (neuvažujte unární mínus).
 *
 * 2. Hodnoty ve výrazu jsou reprezentovány jednoznakovými identifikátory
 *    a číslicemi - 0..9, a..z, A..Z (velikost písmen se rozlišuje).
 *
 * 3. Ve výrazu může být použit předem neurčený počet dvojic kulatých
 *    závorek. Uvažujte, že vstupní výraz je zapsán správně (neošetřujte
 *    chybné zadání výrazu).
 *
 * 4. Každý korektně zapsaný výraz (infixový i postfixový) musí být uzavřen
 *    ukončovacím znakem '='.
 *
 * 5. Při stejné prioritě operátorů se výraz vyhodnocuje zleva doprava.
 *
 * Poznámky k implementaci
 * -----------------------
 * Jako zásobník použijte zásobník znaků Stack implementovaný v příkladu c202.
 * Pro práci se zásobníkem pak používejte výhradně operace z jeho rozhraní.
 *
 * Při implementaci využijte pomocné funkce untilLeftPar a doOperation.
 *
 * Řetězcem (infixového a postfixového výrazu) je zde myšleno pole znaků typu
 * char, jenž je korektně ukončeno nulovým znakem dle zvyklostí jazyka C.
 *
 * Na vstupu očekávejte pouze korektně zapsané a ukončené výrazy. Jejich délka
 * nepřesáhne MAX_LEN-1 (MAX_LEN i s nulovým znakem) a tedy i výsledný výraz
 * by se měl vejít do alokovaného pole. Po alokaci dynamické paměti si vždycky
 * ověřte, že se alokace skutečně zdrařila. V případě chyby alokace vraťte namísto
 * řetězce konstantu NULL.
 *
 * @param infixExpression vstupní znakový řetězec obsahující infixový výraz k převedení
 *
 * @returns znakový řetězec obsahující výsledný postfixový výraz
 */
char *infix2postfix( const char *infixExpression ) {
	char* postfixExpression = malloc(sizeof(char) * MAX_LEN); //posledny prvok je '\0'
	if(postfixExpression == NULL){
		return NULL; //Ak alokacia zlyahala, vraciame NULL
	}
	unsigned postfixExpressionLength = 0; //Aktualna dlzka/pozicia volnej polozky retazca
	Stack stack;
	Stack_Init(&stack);
	for(int i = 0; infixExpression[i] != '\0'; i++){//Prejdeme cely retazec
		if(infixExpression[i] >= '0' && infixExpression[i] <= '9'){  //Ak ide o cisla alebo
			while(infixExpression[i] >= '0' && infixExpression[i] <= '9'){ //loopujeme pre dalsie
				postfixExpression[postfixExpressionLength] = infixExpression[i]; //cifry
				postfixExpressionLength++;
				i++;
			}
			i--; // opat kompenzujeme for ako v eval
		}
		else if((infixExpression[i] >= 'a' && infixExpression[i] <= 'z') ||
				(infixExpression[i] >= 'A' && infixExpression[i] <= 'Z')){ // premenná
			postfixExpression[postfixExpressionLength] = infixExpression[i];
			postfixExpressionLength++;
		}

		else if(infixExpression[i] == '('){			//Ak ide o lavu zatvorku, vlozime ju do
			Stack_Push(&stack, infixExpression[i]);	// zasobniku
		}
		else if(infixExpression[i] == ')'){			//Ak ide o pravu zatvorku, volame pomocnu
			untilLeftPar(&stack, postfixExpression, &postfixExpressionLength);//funkciu
		}
		else if(infixExpression[i] == '='){			//Ak je to znak '=', cely zasobnik
			while(!Stack_IsEmpty(&stack)){			// vzprazdnime, teda ulozime si top do 
				char top;							// pomocnej premennej, a premmennu vlozime
				Stack_Top(&stack, &top);			// do vyrazu, nasledne zvacsime index volnej
				postfixExpression[postfixExpressionLength] = top;	//polozky v retazci a vyhodime
				postfixExpressionLength++;			// prvok zo zasobniku, opakujeme dokym nie je 
				Stack_Pop(&stack);					// prazdny, potom na koniec pridame '=' a '\0'
			}
			postfixExpression[postfixExpressionLength] = '=';
			postfixExpression[postfixExpressionLength+1] = '\0';
		}
		else{										//Ak ide o operator, volame pomocnu funkciu 
			doOperation(&stack, infixExpression[i], postfixExpression, &postfixExpressionLength);
		}

	}
	Stack_Dispose(&stack);	  //Na konci uvolnime stack
	return postfixExpression; // a vratime vyraz 
}


/**
 * Pomocná metoda pro vložení celočíselné hodnoty na zásobník.
 *
 * Použitá implementace zásobníku aktuálně umožňuje vkládání pouze
 * hodnot o velikosti jednoho byte (char). Využijte této metody
 * k rozdělení a postupné vložení celočíselné (čtyřbytové) hodnoty
 * na vrchol poskytnutého zásobníku.
 *
 * @param stack ukazatel na inicializovanou strukturu zásobníku
 * @param value hodnota k vložení na zásobník
 */
void expr_value_push( Stack *stack, int value ) {
	if (stack->topIndex + 4 >= STACK_SIZE) {//Kontrolujem ci sa zmestia 4bajty (1 int)
		Stack_Error(SERR_PUSH);
		return;
	}
	//Metoda Little-endian (od najnizsieho bajtu) rozlozim 
	unsigned char first  = (value) & 0xFF;	    // int ma 4 bajty a char 1 takze
	unsigned char second = (value >> 8) & 0xFF; // 4 sloty budeme potrebovat
	unsigned char third  = (value >> 16) & 0xFF;// "pouzijeme masku" vid ISU
	unsigned char forth  = (value >> 24) & 0xFF;// teda berieme len spodny bajt
	Stack_Push(stack, (char)first);				// a vlozime ho do zasobniku
	Stack_Push(stack, (char)second);
	Stack_Push(stack, (char)third);
	Stack_Push(stack, (char)forth);
}

/**
 * Pomocná metoda pro extrakci celočíselné hodnoty ze zásobníku.
 *
 * Využijte této metody k opětovnému načtení a složení celočíselné
 * hodnoty z aktuálního vrcholu poskytnutého zásobníku. Implementujte
 * tedy algoritmus opačný k algoritmu použitému v metodě
 * `expr_value_push`.
 *
 * @param stack ukazatel na inicializovanou strukturu zásobníku
 * @param value ukazatel na celočíselnou proměnnou pro uložení
 *   výsledné celočíselné hodnoty z vrcholu zásobníku
 */
void expr_value_pop( Stack *stack, int *value ) {
	unsigned char first, second, third, forth;//Vzdy vyberieme hodnotu z top, 
	Stack_Top(stack, (char*)&forth);		  // ulozime ju do premennej a 
	Stack_Pop(stack);						  // vyhodime ju zo zasobnika.
	Stack_Top(stack, (char*)&third);		  //Na konci poskladame v poradi
	Stack_Pop(stack);						  // Little-Endian tak ako sme aj
	Stack_Top(stack, (char*)&second);		  // pushovali.
	Stack_Pop(stack);
	Stack_Top(stack, (char*)&first);
	Stack_Pop(stack);
	*value = ((int)first | ((int)second << 8) | ((int)third << 16) | ((int)forth << 24));
}


/**
 * Tato metoda provede vyhodnocení výrazu zadaném v `infixExpression`,
 * kde hodnoty proměnných použitých v daném výrazu jsou definovány
 * v poli `variableValues`.
 *
 * K vyhodnocení vstupního výrazu využijte implementaci zásobníku
 * ze cvičení c202. Dále také využijte pomocných funkcí `expr_value_push`,
 * respektive `expr_value_pop`. Při řešení si můžete definovat libovolné
 * množství vlastních pomocných funkcí.
 *
 * Předpokládejte, že hodnoty budou vždy definovány
 * pro všechy proměnné použité ve vstupním výrazu.
 *
 * @param infixExpression vstupní infixový výraz s proměnnými
 * @param variableValues hodnoty proměnných ze vstupního výrazu
 * @param variableValueCount počet hodnot (unikátních proměnných
 *   ve vstupním výrazu)
 * @param value ukazatel na celočíselnou proměnnou pro uložení
 *   výsledné hodnoty vyhodnocení vstupního výrazu
 *
 * @returns true v případě úspěšného vyhodnocení daného výrazu
 * 	 na základě poskytnutých hodnot proměnných, false jinak
 */
bool eval( const char *infixExpression, VariableValue variableValues[], int variableValueCount, int *value ) {
	Stack stack;
	Stack_Init(&stack); //Vytvorenie zasobniku
	char* postFix; 		//Polska notacia po prevedeni z infixovej
	postFix = infix2postfix(infixExpression); //Zavolanie prevadzajucej funkcie
	if(postFix == NULL){
		return false;	//Overenie ci postFix obsahuje retazec z volanej funkcie
	}

	for(int i = 0; postFix[i] != '\0'; i++){		//Prejdeme cely vyraz, 
		if(postFix[i] >= '0' && postFix[i] <= '9'){ // ak ide o cisla
			int num = 0;							// pomocna premenna
			while(postFix[i] >= '0' && postFix[i] <= '9'){  // readujeme vsetky cifry
				num = num*10 + (postFix[i] - '0');
				i++;
			}
			expr_value_push(&stack, num);
			i--; 									// kompenzacia foru
		}
		else if((postFix[i] >= 'a' && postFix[i] <= 'z')||	//Ak ide o pismena
				(postFix[i] >= 'A' && postFix[i] <= 'Z')){ 
			int actualValue; 							
			for(int j = 0; j < variableValueCount; j++){
				if(variableValues[j].name == postFix[i]){
					actualValue = variableValues[j].value;
					break;
				}
			}
			expr_value_push(&stack, actualValue);
		}
		else if(postFix[i] == '*' || postFix[i] == '/' || postFix[i] == '+' || postFix[i] == '-'){
			int value1, value2, result = 0;	//Ak ide o operatory, vezmene zo zasobniku dve premenne,
			expr_value_pop(&stack, &value2);	// vykoname operaciu a vratime vysledok do zasobniku.
			expr_value_pop(&stack, &value1);	// (Zasobnik funguje LastInFirstOut takze naopak pop)

			if(postFix[i] == '*'){ result = value1 * value2; }		//Pripad nasobenia
			else if(postFix[i] == '/'){								//Pripad delenia
				//printf("HODNOTA: %i\n", value2);
				if(value2 == 0){
					free(postFix);
					Stack_Dispose(&stack);
					return false;
				}
				result = value1 / value2; 
			}	
			else if(postFix[i] == '+'){ result = value1 + value2; }	//Pripad scitania
			else{ result = value1 - value2;}						//Pripad odcitania
			expr_value_push(&stack, result);						//Vratime vysledok

		}
	}
	expr_value_pop(&stack, value); 			//Posledna polozka je '='
	free(postFix); 							//Uvolnime retazec
	Stack_Dispose(&stack);					//Uvolnnime stack
	return true;
}
//opravene 18.10.25

/* Konec c204.c */