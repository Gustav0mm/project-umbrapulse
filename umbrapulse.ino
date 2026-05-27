// Constantes
const byte BTN1=2, BTN2=3, BTN3=4, GREEN=5, BLUE=6, RED=7, BIP=8;

// Estados
bool estadoGreen = false;
bool estadoBlue  = false;
bool estadoRed   = false;


// Controle dos Botões
bool ultimoBTN1 = HIGH;
bool ultimoBTN2 = HIGH;
bool ultimoBTN3 = HIGH;

void setup()
{
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(RED, OUTPUT);

  pinMode(BIP, OUTPUT);

  Serial.begin(9600);
}

void loop()
{
  bool leituraBTN1 = digitalRead(BTN1);
  bool leituraBTN2 = digitalRead(BTN2);
  bool leituraBTN3 = digitalRead(BTN3);

// BTN1
  if (leituraBTN1 == LOW && ultimoBTN1 == HIGH)
  {
    bool estadoAnterior = estadoGreen;

    desligarTudo();

    estadoGreen = !estadoAnterior;

    delay(200);
  }

// BTN2
  if (leituraBTN2 == LOW && ultimoBTN2 == HIGH)
  {
    bool estadoAnterior = estadoBlue;

    desligarTudo();

    estadoBlue = !estadoAnterior;

    delay(200);
  }

// BTN3
  if (leituraBTN3 == LOW && ultimoBTN3 == HIGH)
  {
    bool estadoAnterior = estadoRed;

    desligarTudo();

    estadoRed = !estadoAnterior;

    delay(200);
  }


// Atualiza Estado Anterior
  ultimoBTN1 = leituraBTN1;
  ultimoBTN2 = leituraBTN2;
  ultimoBTN3 = leituraBTN3;
  
  executarEstados();
}

// Executa os Modos
void executarEstados()
{
  
// Verde
  if (estadoGreen)
  {
    digitalWrite(GREEN, HIGH);
    digitalWrite(BLUE, LOW);
    digitalWrite(RED, LOW);

    noTone(BIP);

    Serial.println("Chamando cuidador");
  }

// Azul
  else if (estadoBlue)
  {
    digitalWrite(GREEN, LOW);
    digitalWrite(BLUE, HIGH);
    digitalWrite(RED, LOW);

    tone(BIP, 700);

    Serial.println("Solicitando ajuda");
  }

// Vermelho
  else if (estadoRed)
  {
    digitalWrite(GREEN, LOW);
    digitalWrite(BLUE, LOW);
    digitalWrite(RED, HIGH);

    tone(BIP, 1500);

    Serial.println("EMERGENCIA");
  }

// Desligado
  else
  {
    digitalWrite(GREEN, LOW);
    digitalWrite(BLUE, LOW);
    digitalWrite(RED, LOW);

    noTone(BIP);
  }
}

// Desliga Todos os Modos
void desligarTudo()
{
  estadoGreen = false;
  estadoBlue  = false;
  estadoRed   = false;
}
