#include <Arduino.h>

// parametri del filtro complementare
const float tau = 4000.0; // costante di tempo del filtro complementare in ms
float alpha = 0.0;        // coefficiente del filtro complementare
// periodo di campionamento in ms
const unsigned long Tc = 2000;
// valore della media
float media = 0.0;

// funzione per il calcolo di alpha del filtro complementare
float calculateAlpha(float tau, unsigned long dt);

// funzione di conversione del dato dell'ADC in tensione
float convertADC(int adcValue);

// calcolo della media filtrata con il filtro complementare
float calculateFilteredAverage(float currentSample);

void setup()
{
  // inizializzazione del filtro complementare
  alpha = calculateAlpha(tau, Tc);
  // primo valore della media è uguale al primo campione
  media = convertADC(analogRead(A0));

  // attivazione porta seriale
  Serial.begin(115200);
  Serial.print("Media iniziale: ");
  Serial.println(media);
}

void loop()
{
  // ogni 2 secondi campiona l'ingresso analogico, convertilo in tensione e aggiorna la media filtrata

  // uso la millis() per gestire il campionamento ogni Tc millisecondi
  static unsigned long lastSampleTime = 0;
  unsigned long currentTime = millis();
  if (currentTime - lastSampleTime > Tc)
  {
    float currentSample = convertADC(analogRead(A0));
    float filteredAverage = calculateFilteredAverage(currentSample);
    Serial.print("Campione corrente: ");
    Serial.print(currentSample);
    Serial.print("  Media filtrata: ");
    Serial.println(filteredAverage);
    lastSampleTime = currentTime;
  }

}

// funzione per il calcolo di alpha del filtro complementare
float calculateAlpha(float tau, unsigned long Tc)
{
  return tau / (tau + Tc);
}

// funzione di conversione del dato dell'ADC in tensione
float convertADC(int adcValue)
{
  return (adcValue * 5.0) / 1023.0;
}

// calcolo della media filtrata con il filtro complementare
float calculateFilteredAverage(float currentSample)
{
  media = alpha * media + (1 - alpha) * currentSample;
  return media;
}