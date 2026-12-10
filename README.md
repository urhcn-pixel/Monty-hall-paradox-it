Simulatore del Monty Hall Paradox

ATTENZIONE: quando colleghi arduino al USB, prima spegni allimentazione esterna (pila 9V)

Gioco con tre livelli:

  I scegli: scegli una delle tre possibilità, si accende LED gialo, premi avanti
  
  II cambia: il LED rosso mostra una delle possibilità, che non e giusta,
  possiamo scegliere tra la porta che non abbiamo scelto (e non sono quella mostrata
  dal LED rosso) o possiamo proseguire senza cambiare la scelta, premi avanti

  III fine: il LED verde mostra la porta giusta, sopra si accende LED verde, che ci mostra,
  che abbiamo vinto, in altro caso si accende LED rosso. Per iniziare nuovo gioco premi avanti

Possiamo anche collegare arduino via USB (arduino con USB-c) al computer (in questo caso
spegniamo il pulsante, che collega la pila 9V al arduino):

  Installiamo e accendiamo Arduino IDE 1.x e via USB monitor (baud 9600) possiamo guardare la
  statistica dei giochi.

  Se colleghiamo arduino via USB al cellulare, possiamo guardare la statistica via qualsiasi
  Arduino serial monitor app (per esempio: Arduino-ESP Serial Monitor). 9V allimentazione deve
  essere sempre spenta.

Se vogliamo salvare i dati al dei giochi al EEPROM prima che spegniamo 9V allimentazione o
stacchiamo dal USB:

  Quando siamo al III livello, premiamo pulsanti 1 e 2 per almeno due secondi, le LED verdi ci
  segnalano la fine della operazione

  Se vogliamo pulire i dati salvati, quando siamo al III livello, premiamo pulsanti 1 e 3 per almeno
  due secondi, le LED rossi ci segnalano la fine della operazione

Altre informazioni:

  Arduino NANO
  ATmega 328p (new bootloader)
