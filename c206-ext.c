/*
 *  Předmět: Algoritmy (IAL) - FIT VUT v Brně
 *  Rozšíření pro příklad c206.c (Dvousměrně vázaný lineární seznam)
 *  Vytvořil: Daniel Dolejška, září 2024
 */

#include "c206-ext.h"

bool error_flag;
bool solved;

/**
 * Tato metoda simuluje příjem síťových paketů s určenou úrovní priority.
 * Přijaté pakety jsou zařazeny do odpovídajících front dle jejich priorit.
 * "Fronty" jsou v tomto cvičení reprezentovány dvousměrně vázanými seznamy
 * - ty totiž umožňují snazší úpravy pro již zařazené položky.
 * 
 * Parametr `packetLists` je dvousměrně vázaný seznam a jako položky obsahuje
 * jednotlivé seznamy (fronty) paketů (`QosPacketListPtr`). Pokud fronta
 * s odpovídající prioritou neexistuje, tato funkce ji alokuje a inicializuje.
 * Za jejich korektní uvolnení odpovídá volající.
 * 
 * V případě, že by po zařazení paketu do seznamu počet prvků v cílovém seznamu
 * překročil stanovený MAX_PACKET_COUNT, dojde nejdříve k promazání položek seznamu.
 * V takovémto případě bude každá druhá položka ze seznamu zahozena nehledě
 * na její vlastní prioritu ovšem v pořadí přijetí.
 * 
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param packet Ukazatel na strukturu přijatého paketu
 */
void receive_packet( DLList *packetLists, PacketPtr packet ) {
	if (packetLists == NULL) return;				//Kontrola packetListu

    DLLElementPtr tmp = packetLists->firstElement;	// packetLists = zoznam(A), (tmp je prva fronta)
    QosPacketListPtr front = NULL;					// zoznam(B)

    while (tmp != NULL) {							//Prechadzame zoznamom vsetkych front
        QosPacketListPtr qosFront = (QosPacketListPtr)tmp->data; // zoznam(C)
        if (qosFront->priority == packet->priority) {//Nasli sme danu packetu
            front = qosFront;
            break;
        }
        tmp = tmp->nextElement;						//pokracujeme na dalsi uzol
    }

    if (tmp == NULL) {	//Ak fronta nebola najdena, sme na konci zoznamu, vytvorime novu
        QosPacketListPtr newFront = malloc(sizeof(QosPacketList));//a skontrolujeme allokaciu
        if (newFront == NULL) return;

        newFront->priority = packet->priority;
        newFront->list = malloc(sizeof(DLList));
        if (newFront->list == NULL) { free(newFront); return; }
        DLL_Init(newFront->list);	//Inicializujeme tuto frontu a pridame ju do zoznamu(A)

        DLL_InsertLast(packetLists, (long)newFront); // na koniec nech zachovame poradie
        DLL_InsertLast(newFront->list, (long)packet);// a packet vlozime do novovytvorenej fronty
        front = newFront;
    } 
	else {	//Ak sme nasli frontu, vlozime do nej zadany packet
        DLL_InsertLast(front->list, (long)packet);
    }

    if (front->list->currentLength > MAX_PACKET_COUNT) {   //Ak prekrocime maximalny pocet
        DLLElementPtr current = front->list->firstElement; // premaze kazdu druhu polozku
        DLLElementPtr afterCurrent = current->nextElement; //Dva pomocne uzly za sebou 
        while (current != NULL && afterCurrent != NULL) {  //Dokym nebudeme na konci zoznamu
            current->nextElement = afterCurrent->nextElement; //Prepojime ukazatele ob dva
            if (current->nextElement != NULL) {			   //Ak existuje dalsi prvok
                current->nextElement->previousElement = current;
            }
            free(afterCurrent);			//Vycistime vzdy nasledovnika a posunieme sa dalej
            current = current->nextElement; // v zozname a nastavime nasledovnika (ak existuje)
            if (current != NULL) {
                afterCurrent = current->nextElement;
            } else {
                afterCurrent = NULL;
            }
        }
    }
}

/**
 * Tato metoda simuluje výběr síťových paketů k odeslání. Výběr respektuje
 * relativní priority paketů mezi sebou, kde pakety s nejvyšší prioritou
 * jsou vždy odeslány nejdříve. Odesílání dále respektuje pořadí, ve kterém
 * byly pakety přijaty metodou `receive_packet`.
 * 
 * Odeslané pakety jsou ze zdrojového seznamu při odeslání odstraněny.
 * 
 * Parametr `packetLists` obsahuje ukazatele na jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Parametr `outputPacketList` obsahuje ukazatele na odeslané pakety (`PacketPtr`).
 * 
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param outputPacketList Ukazatel na seznam paketů k odeslání
 * @param maxPacketCount Maximální počet paketů k odeslání
 */
void send_packets( DLList *packetLists, DLList *outputPacketList, int maxPacketCount ) {
	
	if (outputPacketList == NULL || packetLists == NULL) { //Ak su neinicializovane 
		return; 
	}
    int sentPackets = 0;		//Pomocne pocitadlo odoslanych packetov 

    while (sentPackets < maxPacketCount) { //Dokym nepresiahneme maximalny pocet odoslania packetov 
        int maxPriorityPacket = -1;		   //Pociatocna priorita je neexistujuca
        QosPacketListPtr bestFront = NULL; //Tu bude ulozena fronta po vybere priority	

        DLLElementPtr tmp = packetLists->firstElement; //Prva polozka z packetListu
        while (tmp != NULL) { //Prejdeme cely zoznam a z kazdeho uzlu (fronty) ziskame prioritu
            QosPacketListPtr qosFront = (QosPacketListPtr)tmp->data; //Ziskame zoznam(B), 
            if (qosFront->list->firstElement != NULL) {// to su vlastne data listu(A)
                if (qosFront->priority > maxPriorityPacket) { //Kontrolujeme ci dana fronta nie je prazdna,
                    maxPriorityPacket = qosFront->priority;	// ak nie, ulozime jej packet pre compare
                    bestFront = qosFront;	//a zistime ci sa jedna o najvyssiu prioritu, ak ano updatneme 
                }							// maximalnu prioritu a ulozime si frontu ktora ju vlastni
            }
            tmp = tmp->nextElement;         //posunieme sa na dalsi prvok
        }

        if (bestFront == NULL) break;		//Nie je co posielat,, koncime

        //Ak sa nasla fronta s najvacsou prioritou, odosleme jej packet do outputu, vymazeme ho
        PacketPtr packetToSend = (PacketPtr)bestFront->list->firstElement->data;// z fronty a 
        DLL_InsertLast(outputPacketList, (long)packetToSend);			   // zvysime pocitadlo
        DLL_DeleteFirst(bestFront->list);
        sentPackets++;
    }
}