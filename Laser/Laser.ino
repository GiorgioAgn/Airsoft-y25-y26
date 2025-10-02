// Definizioni dei Pin
const int PIN_SENSORE_LDR = A0;   // Pin analogico LDR
const int PIN_BUZZER = 8;         // Pin digitale Buzzer attivo

// Variabile di Calibrazione
// **IMPORTANTE:** Questo valore deve essere superiore al valore letto in condizione di luce ambiente.
// Se il valore letto è SUPERIORE a questa soglia (colpito dal laser), l'allarme SCATTA.
// Inizialmente, 600 è un buon punto di partenza, ma va calibrato.
const int SOGLIA_ALLARME = 600; 

void setup() {
  // Imposta il pin del buzzer come OUTPUT
  pinMode(PIN_BUZZER, OUTPUT);
  
  // Avvia la comunicazione seriale per il debug e la calibrazione
  Serial.begin(9600);
  Serial.println("--- Bersaglio Laser Avviato ---");
}

void loop() {
  // Legge il valore del sensore LDR (il valore sarà tra 0 e 1023)
  int valoreLDR = analogRead(PIN_SENSORE_LDR);

  // Stampa il valore per il debug
  Serial.print("Valore LDR: ");
  Serial.println(valoreLDR);

  // LOGICA DI BERSAGLIO:
  // Se il valore letto è ALTO (colpito dal laser)
  if (valoreLDR > SOGLIA_ALLARME) {
    
    // 1. BERSAGLIO COLPITO!
    // Attiva il buzzer
    digitalWrite(PIN_BUZZER, HIGH); 
    
    Serial.println("!!! BERSAGLIO COLPITO! !!!");
    
    // Suona per un breve tempo per segnalare il colpo (1 secondo)
    delay(1000); 
    
    // 2. Disattiva l'allarme
    digitalWrite(PIN_BUZZER, LOW);
    
    // Lunga pausa dopo il colpo per evitare che un singolo colpo
    // attivi il buzzer più volte di seguito.
    delay(5000); 
    
  } else {
    // Stato Normale / Laser non colpisce
    digitalWrite(PIN_BUZZER, LOW); 
  }
}