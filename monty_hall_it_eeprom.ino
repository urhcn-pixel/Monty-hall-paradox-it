#include <Arduino.h>
#include <EEPROM.h>


unsigned long start_millis;   //inizio millis
unsigned long end_millis;  //fine millis
int random_number;    //numero casuale
int d_time;    //differenza del tempo
//int cycles;    //numero dei giochi
int choice;    //pin porta scelta
int random_ledpin;    //pin casuale, che poi accende led giusto
int chosen_ledpin;    //pin porta scelta
int wrong_ledpin;    //pin porta sbagliata
int wrong_if_right;    //porta sbagliata se prima scelta e giusta
int wrong_door;    //per calculare la porta sbagliata se prima scelta e giusta
int first_choice;   //prima scelta
int last_choice;   //ultima valida seconda scelta
int not_changed;    //vittoria senza cambio
int changed;    //vittoria con scelta cambiata
//int victory;    //numero delle vittorie
//int defeat;    //numero delle sconfitte
boolean victorious; //vittoria (true/false)
int not_changed_percent;    //percentualità delle vittorie senza cambiare scelta
int changed_percent;    //percentualità delle vittorie con cambio della scelta
int changed_cycles;    //numero dei giochi con cambio
int not_changed_cycles;    //numero dei giochi senza cambio
const int cpadd = 0;    //changed indirizzo
const int ncpadd = 2;   //not_changed indirizzo
const int ccadd = 4;   //changed_cycles indirizzo
const int ncadd = 6;    //not_changed_cycles indirizzo
const int magic = 123;   //per vedere se eeprom tiene qualcosa
const int magicadd = 8;

void setup() {
  Serial.begin(9600);
  pinMode(2, OUTPUT);     //casuale led 0
  pinMode(3, OUTPUT);     //casuale led 1
  pinMode(4, OUTPUT);     //casuale led 2
  
  pinMode(5, INPUT_PULLUP); //pulsante per avanzare in livello e per generare numeri casuali
  
  pinMode(6, INPUT_PULLUP); //pulsante 0
  pinMode(7, INPUT_PULLUP); //pulsante 1
  pinMode(8, INPUT_PULLUP); //pulsante 2
  
  pinMode(9, OUTPUT);     //scelta led 0
  pinMode(10, OUTPUT);    //scelta led 1
  pinMode(11, OUTPUT);    //scelta led 2
  
  pinMode(14, OUTPUT);    //porta sbagliata led 0
  pinMode(15, OUTPUT);    //porta sbagliata led 1
  pinMode(16, OUTPUT);    //porta sbagliata led 2
  
  pinMode(13, OUTPUT);    //vittoria led
  pinMode(17, OUTPUT);    //sconfitta led
  
  pinMode(12, OUTPUT);    //livello led 1
  pinMode(18, OUTPUT);    //livello led 2
  pinMode(19, OUTPUT);    //livello led 3

  not_changed_percent = 0;
  changed_percent = 0;
  
  if(EEPROM.read(magicadd) == magic){   // verifichiamo, se c'è qualcosa nell EEPROM
    EEPROM.get(cpadd, changed);
    EEPROM.get(ncpadd, not_changed);
    EEPROM.get(ccadd, changed_cycles);
    EEPROM.get(ncadd, not_changed_cycles);

    if(not_changed_cycles != 0){
    not_changed_percent = (not_changed * 100) / not_changed_cycles;
  }
  if (changed_cycles != 0){
    changed_percent = (changed * 100) / changed_cycles;
  }
    
    Serial.println("Percentuale di vittorie cambiando o non cambiando porta");
    Serial.print("Cambiata:\t");
    Serial.print(changed_percent);
    Serial.print("%\t\tNon cambiata:\t");
    Serial.print(not_changed_percent);
    Serial.println("%");
    Serial.println("Numero di partite giocate per ciascuna modalità");
    Serial.print("Cambiata:\t");
    Serial.print(changed_cycles);
    Serial.print("\t\tNon cambiata:\t");
    Serial.println(not_changed_cycles);
    } else {
      not_changed_cycles = 0;
      changed_cycles = 0;
      changed = 0;
      not_changed = 0;
    }
  
  random_number = 0;
  //cycles = 0;
  choice = 0;
  random_ledpin = 3;
  //victory = 0;
  //defeat = 0;
}

void loop() {

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Primo livello, generiamo il numero casuale con misurare il tempo, quando il pulsante e premuto

  //cycles = cycles + 1;
  //Quando vuoi salvare (funzione get()), devi premere pulsanti 0 e 1 per 3 secondi, le luci verdi segnalano il compimento dell processo
  while(digitalRead(5) == HIGH){
    if(digitalRead(6) == LOW && digitalRead(7) == LOW && digitalRead(8) == HIGH){
     delay(3000);
     if(digitalRead(6) == LOW && digitalRead(7) == LOW && digitalRead(8) == HIGH){
      get();
      digitalWrite(2, HIGH);
      digitalWrite(3, HIGH);
      digitalWrite(4, HIGH);
      delay(200);
      digitalWrite(2, LOW);
      digitalWrite(3, LOW);
      digitalWrite(4, LOW);
      delay(400);
      digitalWrite(2, HIGH);
      digitalWrite(3, HIGH);
      digitalWrite(4, HIGH);
      delay(200);
      digitalWrite(2, LOW);
      digitalWrite(3, LOW);
      digitalWrite(4, LOW);
     }
    }
    //Quando vuoi pulire (funzione reset()), devi premere pulsanti 0 e 2, le luci rossi segnalano il compimento dell processo
    if(digitalRead(6) == LOW && digitalRead(7) == HIGH && digitalRead(8) == LOW){
     delay(3000);
     if(digitalRead(6) == LOW && digitalRead(7) == HIGH && digitalRead(8) == LOW){
      reset();
      not_changed_cycles = 0;
      changed_cycles = 0;
      changed = 0;
      not_changed = 0;
      changed_percent = 0;
      not_changed_percent = 0;
      digitalWrite(14, HIGH);
      digitalWrite(15, HIGH);
      digitalWrite(16, HIGH);
      delay(200);
      digitalWrite(14, LOW);
      digitalWrite(15, LOW);
      digitalWrite(16, LOW);
      delay(400);
      digitalWrite(14, HIGH);
      digitalWrite(15, HIGH);
      digitalWrite(16, HIGH);
      delay(200);
      digitalWrite(14, LOW);
      digitalWrite(15, LOW);
      digitalWrite(16, LOW);
     }
    }
    
   }
   
  start_millis = millis();
  delay(30);
  while(digitalRead(5) == LOW){}
  delay(30);
  end_millis = millis();
  
  // Mettiamo al zero o spegniamo tutto dal gioco precedente
  digitalWrite(random_ledpin, LOW);
  digitalWrite (chosen_ledpin, LOW);
  digitalWrite (wrong_ledpin, LOW);
  digitalWrite (13, LOW);
  digitalWrite (17, LOW);

  d_time = end_millis - start_millis;
  random_number = (d_time % 3);           // Generiamo numero casuale tra 0 e 2
  random_ledpin = random_number + 2;
  
  digitalWrite(19, LOW);    //cambiamo il led indicativo del livello
  digitalWrite(12, HIGH);
  
  //Serial.print(d_time);
  //Serial.println("ms");
  //Serial.println(random_number);

  // Al fine del primo livello scegliamo nostro pulsante, posiamo scegliere fino a quando vogliamo, fine a quando il pulsante per avanzare in livello (pin 5) non e premuto

  while(digitalRead(6) == HIGH && digitalRead(7) == HIGH && digitalRead(8) == HIGH){}
  
  while(digitalRead(5) == HIGH){
    if(digitalRead(6) == LOW){
      choice = 0;
      }
    if(digitalRead(7) == LOW){
      choice = 1;
      }
    if(digitalRead(8) == LOW){
      choice = 2; 
      }
    digitalWrite (chosen_ledpin, LOW);
    chosen_ledpin = choice + 9;
    digitalWrite (chosen_ledpin, HIGH);
  }
  first_choice = choice;
  last_choice = choice;

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Secondo livello, gia iniziato con uscire dal while loop di sopra, quando abbiamo premuto il pulsante sul pin 5, di nuovo misuriamo il numero casuale con il stesso metodo di sopra, sta volta generiamo il numero tra 0 e 1
  
  start_millis = millis();
  //Serial.println("opening wrong port: ...");
    
  delay(30);
  while(digitalRead(5) == LOW){}
  end_millis = millis();
  d_time = end_millis - start_millis;
  wrong_if_right = (d_time % 2) + 1;    // Numero casuale 1 o 2 per aprire la porta sbagliata, se abbiamo scelto al inizio giusta porta, questo numero ci aiuta scegliere tra le due possibilità

  if(random_number == choice){
    wrong_door = (random_number + wrong_if_right) % 3;   // Se porta scelta al inizio è giusta
    } else {
    wrong_door = 3 - random_number - choice;             // Se porta scelta al inizio non è giusta
    }
  wrong_ledpin = wrong_door + 14;
  digitalWrite(wrong_ledpin, HIGH);
  //Serial.println(debug);
  //Serial.print(d_time);
  //Serial.println("ms");

  digitalWrite(12, LOW);  //cambiamo il led indicativo del livello
  digitalWrite(18, HIGH); 

  // Quando la porta sbagliata si apre, possiamo scegliere di nuovo o non scegliere, la scelta sotto porta sbagliata e disattivata, usciamo da questo loop con premere il pulsante su pin 5

  while(true){
    delay(50);
    if(digitalRead(6) == LOW){
      choice = 0;
      }
    if(digitalRead(7) == LOW){
      choice = 1;
      }
    if(digitalRead(8) == LOW){
      choice = 2; 
      }
      digitalWrite (chosen_ledpin, LOW);
    if(choice != wrong_door){         // Per poter uscire soltanto quando la scelta non è stessa come la porta sbagliata gia aperta
      chosen_ledpin = choice + 9;
      if(digitalRead(5) == LOW){
        break;
        }
      } else {                        // Per ignorare, se sono scelta la porta gia mostrata come sbagliata
      choice = last_choice;  
    }
    digitalWrite (chosen_ledpin, HIGH);
    last_choice = choice;
  }

  digitalWrite (chosen_ledpin, HIGH);

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terzo livello, accendiamo la luce giusta, il led che ci indica la vittoria o il fallimento, calcoliamo la statistica e la stampiamo via serial monitor

  digitalWrite(18, LOW);   //cambiamo il led indicativo del livello
  digitalWrite(19, HIGH);

  digitalWrite(random_ledpin, HIGH);
  if(random_number == choice){
    digitalWrite(13, HIGH);
    //victory = victory + 1;
    victorious = true;
    } else {
    digitalWrite(17, HIGH);
    //defeat = defeat + 1;
    victorious = false;
    }
    
  if(victorious){
    if(choice == first_choice) {
      not_changed = not_changed + 1;
      //Serial.println("Not changed");
      } else {
      changed = changed + 1;
      //Serial.println("Changed");
      }
    }

  if (choice == first_choice){
    not_changed_cycles = not_changed_cycles + 1;
    } else {
    changed_cycles = changed_cycles + 1;
    }
    
  if(not_changed_cycles != 0){
    not_changed_percent = (not_changed * 100) / not_changed_cycles;    //percentualità delle vittorie senza cambiare la porta
  }
  if (changed_cycles != 0){
    changed_percent = (changed * 100) / changed_cycles;    //percentualità delle vittorie con la porta cambiata
  }


    Serial.println("Percentuale di vittorie cambiando o non cambiando porta");
    Serial.print("Cambiata:\t");
    Serial.print(changed_percent);
    Serial.print("%\t\tNon cambiata:\t");
    Serial.print(not_changed_percent);
    Serial.println("%");
    Serial.println("Numero di partite giocate per ciascuna modalità");
    Serial.print("Cambiata:\t");
    Serial.print(changed_cycles);
    Serial.print("\t\tNon cambiata:\t");
    Serial.println(not_changed_cycles);

  
  delay(50);
  while(digitalRead(5) == LOW){}
  victorious = false;
  delay(50);
}


// Per scrivere nell EEPROM i variabili
void get() {
  EEPROM.put(cpadd, changed);
  EEPROM.put(ncpadd, not_changed);
  EEPROM.put(ccadd, changed_cycles);
  EEPROM.put(ncadd, not_changed_cycles);
  EEPROM.put(magicadd, magic);    // Per verificare, quando c'è o non c'è qualcosa nell EEPROM
  Serial.println("Salvato");
  }

// Per pulire i variabili dall EEPROM
void reset() {
  EEPROM.put(cpadd, 0);
  EEPROM.put(ncpadd, 0);
  EEPROM.put(ccadd, 0);
  EEPROM.put(ncadd, 0);
  EEPROM.put(magicadd, 0);    // Per verificare, quando c'è o non c'è qualcosa nell EEPROM
  Serial.println("Pulito");
  }
