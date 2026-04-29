//Stella Julie Kolstad, Frida Haugdal Jore, Richard Grevstad og Oda Laugerud Grusd

#include <Adafruit_NeoPixel.h> //bibliotek tilhørende ledlys

//definerer pins:


int knapper[] = {A0,A1,A2};
//pinsene koblet til knapper: land1,land2,land3
int startknapp = 9; 
int lys[] = {2,3,5}; 
//lysene bak knappene (knappene skal lyse når trykket)
int startlys = 6;
int rele[] = {4, 7, 8, 12}; 
//de to første pinsene til ventil 1 og de to siste til ventil 2
const int LED_STRIPE_PIN =10;


//tidtaker-variabler:

unsigned long starttid_riste = 0;
//tid skal tas fra man begynner å riste
unsigned long tid4 = 5000;
//maks tid man skal riste

unsigned long tid_knapp_1 = 0; 
//tiden skal tas fra man trykker knappen
unsigned long tid2 = 10000; 
//tid man har fra man trykker på knapp for land til man trykker på startknapp

unsigned long tid_startlys_1 = 0; 
//tiden skal tas mellom blink fra startlys
unsigned long tid3 = 500; 
//tid mellom blink på startlyset

unsigned long previousTime = 0; 
//tid skal tas mellom hvert stempel-utslag
unsigned long previousTime2 = 0;
//de to stemplene forholder seg til ulik tid
unsigned long timer[] = {200, 400, 600}; 
//tiden mellom utslag fra stempler (jordskjelv)
//3 forskjellige nivåer, lavest tall=mest jordskjelv

unsigned long led_stripe_tid1 = 0;
//tid skal tas mellom hvert lys i ledstripen som går på
unsigned long led_ventetid = 50;
//etter 50 millisekunder skal neste lys i stripen gå på


//variabler:

volatile int land_valgt = 0;
//land1=chile, land2=japan, land3=Island
volatile int land_videre = 0;
const int ANTALL_LEDS = 100;
//totalt antall leds på ledstripen
const int antall_leds_land = 33;
//så mange av de som skal lyse ved et land/tektonsk plate
volatile int lengde_led_stripe_land = 0;
//variabel som endres etter hvilket land som er valgt.
//Sier hvor lang det lengste intervallet av ledstripen er (det er 2-3 intervaller per land)
volatile int steg = 0;
//brukes når ledlysene skal lyse i mønster ved tektonske plater. 
const int antall_rele = sizeof(rele)/sizeof(rele[0]);


//definerer til led stripe


Adafruit_NeoPixel stripe(ANTALL_LEDS,LED_STRIPE_PIN, NEO_GRB + NEO_KHZ800);

const uint32_t oransje = stripe.Color(255, 80, 0);
const uint32_t oransje2 = stripe.Color(255, 60, 0);
const uint32_t farge1 = stripe.Color(0, 180, 0);     // grønn
const uint32_t farge2 = stripe.Color(80, 200, 0);   // lysere grønn
const uint32_t farge3 = stripe.Color(100, 200, 0);   // lys gulgrønn
const uint32_t farge4 = stripe.Color(140, 200, 0);   // gul-grønn
const uint32_t farge5 = stripe.Color(180, 200, 0);   // gul
const uint32_t farge6 = stripe.Color(200, 200, 0);   // gul-oransje
const uint32_t farge7 = stripe.Color(255, 200, 0);    // oransje
const uint32_t farge8 = stripe.Color(255, 100, 0);    // rød-oransje
const uint32_t farge9 = stripe.Color(255, 0, 0);     // rød

const uint32_t farge_richter[]={farge1,farge2,farge3,farge4,farge5,farge6,farge7,farge8,farge9};


//definerer led-posisjoner


const int land_leds[] = {29, 6, 22};
//leds til de spesifikke landene, 
//29 er chile, 6 er japan, og 22 er island

struct Gruppe {
  const int* leds;
  int lengde;
}; //grupperer en array med intervall på ledstripen, sammen med lengden til intervallet

const int chile1_leds[]={30,31,32}; Gruppe chile1 = {chile1_leds, 3};
const int chile2_leds[]={28,27,26}; Gruppe chile2 ={chile2_leds, 3};
Gruppe chile[] = {
  chile1,
  chile2
}; //grupperer to grupper, som har en array, og en lengde hver

const int japan1_leds[]={5,4,3,2,1}; Gruppe japan1 = {japan1_leds, 5};
const int japan2_leds[]={7,8,9,10,11,12}; Gruppe japan2 ={japan2_leds, 6};
const int japan3_leds[]={13,14,15,16,17}; Gruppe japan3 ={japan3_leds, 5};
Gruppe japan[] = {
  japan1,
  japan2,
  japan3
}; //gjør det samme med alle land

const int island1_leds[]={21,20,19,18}; Gruppe island1 = {island1_leds, 4};
const int island2_leds[]={23,24,25}; Gruppe island2 ={island2_leds, 3};
Gruppe island[] = {
  island1,
  island2
};

struct Gruppesamling{
  Gruppe* land;
  int lengde;
}; // kan gruppere flere grupper sammen med antall intervaller hver gruppe har

Gruppesamling alle_land[] = {
  {chile, 2},
  {japan, 3},
  {island, 2}
};

int antall_land = sizeof(alle_land)/sizeof(alle_land[0]);

//definerer led-posisjoner til richter skala

const int level1_leds[]={34,35,36,98,93}; Gruppe level1 = {level1_leds,5};
const int level2_leds[]={37,97,38,96,39}; Gruppe level2 = {level2_leds,5};
const int level3_leds[]={40,95,41,94,42}; Gruppe level3 = {level3_leds,5};
const int level4_leds[]={43,93,44,92,45}; Gruppe level4 = {level4_leds,5};
const int level5_leds[]={46,91,47,90,48,89}; Gruppe level5 = {level5_leds,6};
const int level6_leds[]={49,88,50,87,51,86,52}; Gruppe level6 = {level6_leds,7};
const int level7_leds[]={53,85,54,84,55,83,56}; Gruppe level7 = {level7_leds,7};
const int level8_leds[]={57,82,58,81,59,80,60,79,61,78,77}; Gruppe level8 = {level8_leds,11};
const int level9_leds[]={62,76,63,75,64,74,65,73,66,72,67,71,68,70,69}; Gruppe level9 = {level9_leds,15};

Gruppe richter_island[] = {
  level1,
  level2,
  level3,
  level4
};

Gruppe richter_japan[]={
  level1,
  level2,
  level3,
  level4,
  level5,
  level6
};

Gruppe richter_chile[]={
  level1,
  level2,
  level3,
  level4,
  level5,
  level6,
  level7,
  level8,
  level9
};

Gruppesamling alle_richter[] = {
  {richter_chile, 9},
  {richter_japan, 6},
  {richter_island, 4}
};

const int antall_richter = sizeof(alle_richter)/sizeof(alle_richter[0]);

const int richter_max = 0;//indeksen til det landet i alle_richter som har mest leveler

void setup()
{
  for(int i : rele) { //definerer alle pins i rele-listen til output
    pinMode(i, OUTPUT);
  }
  for(int i : knapper){ //samme med knapper-listen
    pinMode(i, INPUT_PULLUP); //input_pullup for å unngå elektrisk støy
  }
  for(int i : lys) {
    pinMode(i, OUTPUT); //samme med lys-listen
  }
  pinMode(startknapp, INPUT_PULLUP);
  pinMode(startlys, OUTPUT);
  stripe.begin();
  stripe.clear();
  stripe.show();
  randomSeed(analogRead(A5)); 
}

void loop()
{
  unsigned long tid_knapp_2 = millis();
  unsigned long tid_startlys_2 = millis();

  if (land_valgt == 0) {
    skru_av_lys();
    //hvis ingen land er valgt, eller risting har startet, skal det ikke lyse bak knapper
    if (land_videre == 0){
      stripe.clear();
      stripe.show();
      //hvis ingen land er valgt, og det ikke rister, skal det ikke lyse på kartet
    }
  }
  stripe.show();
  startposisjon_stempel(); //verdiene til releet for at konstruksjonen skal stå stabil
  for (int i = 0; i < antall_land; i++) {
    if (digitalRead(knapper[i]) == LOW){ //sjekker om en knapp er trykket
      land_valgt = i+1; //kommuniserer det til resten av koden
      tid_knapp_1=tid_knapp_2; //tar tiden fra knappen er trykket
    }
  	digitalWrite(lys[i], (land_valgt == i + 1) ? HIGH : LOW); 
    //knappen som er trykket lyser, og ingen andre "land"knapper
    stripe.setPixelColor(land_leds[i], (land_valgt == i + 1) ? oransje : 0); 
    //det samme gjelder for posisjonslyset på kartet
    stripe.show(); //viser lyset på led-stripen
    if(land_valgt==i+1){ //sjekker hva det største intervallet av led-lys til tilhørende land er på
      lengde_led_stripe_land=0;
      for(int j = 0; j < alle_land[land_valgt-1].lengde; j++){
        if (alle_land[land_valgt-1].land[j].lengde >= lengde_led_stripe_land){
          lengde_led_stripe_land = alle_land[land_valgt-1].land[j].lengde;
          //setter variabelen "lengde_led_stripe_land" til det største intervallet for landet
        }
      }
    }
  }
  if (land_valgt > 0){ //hvis bruker har valgt et land, blinker det på startlyset
    if(tid_startlys_2-tid_startlys_1 > tid3){
      digitalWrite(startlys, !digitalRead(startlys)); //blinker uten å bruke delay
      tid_startlys_1=tid_startlys_2;
    }
    for (int j = 0; j<alle_richter[richter_max].lengde;j++){ 
      for (int k=0; k<alle_richter[richter_max].land[j].lengde;k++){
        stripe.setPixelColor(alle_richter[richter_max].land[j].leds[k], (j < alle_richter[land_valgt-1].lengde) ? farge_richter[j] : 0); 
        //skrur på lys tilhørende levelen som er valgt, går gjennom alle levler 1 til 9, og skrur av de som ikke gjelder
      }
    }
    stripe.show();
  }
  if(land_valgt > 0 && tid_knapp_2-tid_knapp_1 > tid2 && startknapp==HIGH){ //hvis man ikke trykker på startknapp innen tid2, nullstilles valget
    land_valgt=0;
  }
  if(digitalRead(startknapp) == HIGH){ //når startknappen ikke holdes inne
    starttid_riste = millis(); //tar tiden fra FØR startknappen blir holdt inne
    land_videre = 0; //skal kun være større enn 1 hvis startknappen holdes inne
  }
  if (land_valgt > 0){ //bare hvis bruker har valgt et land gir det en effekt å holde inne startknappen
    while(digitalRead(startknapp) == LOW && millis()-starttid_riste < tid4) { //så lenge startknappen er holdt inne og det ikke har gått lenger enn tid4 skal bruker riste
      skru_av_lys(); //skrur av lysene bak knappene
      if(land_valgt>0){
        land_videre = land_valgt; //tar vare på landet som er valgt
        land_valgt = 0; //nullstiller valg
      }
      unsigned long currentTime = millis(); //tar tiden uten å bruke delay
      unsigned long currentTime2 = millis(); //tar tiden uten å bruke delay
      if (currentTime - previousTime > timer[land_videre-1]) {  //sender signaler til relee hvert timer millisekund
        for(int i=0; i < antall_rele/2; i++) {
          digitalWrite(rele[i], !digitalRead(rele[i])); //setter ventilene til motsatt posisjon, aktiverer jordskjelv
        }
        previousTime = currentTime;
      }
      if (currentTime2 - previousTime2 > (timer[land_videre-1]+random(50,100))) {  //sender signaler til relee hvert timer millisekund
        for(int i = antall_rele/2; i < antall_rele; i++) {
          digitalWrite(rele[i], !digitalRead(rele[i])); //setter ventilene til motsatt posisjon, aktiverer jordskjelv
        }
        previousTime2 = currentTime2;
      }
      unsigned long led_stripe_tid2= millis(); //tar tiden uten å bruke delay
      if(steg <=lengde_led_stripe_land && led_stripe_tid2 - led_stripe_tid1 > led_ventetid){ 
        //itererer gjennom det lengste intervallet med led-lys til landet, hvert led_ventetid millisekund
        for( int j=0; j< (alle_land[land_videre-1].lengde); j++){
          //for løkke som gjentas like mange ganger som det er forskjellige intervall tilhørende landet
          if(steg>0 && steg < (alle_land[land_videre-1].land[j].lengde + 1)){ 
            stripe.setPixelColor(alle_land[land_videre-1].land[j].leds[steg-1], 0);
            //skrur av det forrige lyset som blinket, så lenge løkken ikke er på det første lyset i intervallet, eller mer enn 1 forbi siste lys i intervallet
          }
          if(alle_land[land_videre-1].land[j].lengde>steg){
            stripe.setPixelColor(alle_land[land_videre-1].land[j].leds[steg], oransje2);
            //skrur på lyset, så lenge løkken ikke har iterert forbi lengden til intervallet
          }
        }
      led_stripe_tid1=led_stripe_tid2; //tid-taker variabel
      steg++; 
      stripe.show();
      }
      if(steg==lengde_led_stripe_land+1){
        steg=0;
      }
    }
    
  }
  if (digitalRead(startknapp) == LOW && millis()-starttid_riste > tid4){
    stripe.clear();
    stripe.show();
  }
}

  
void skru_av_lys() //funksjon som skrur av lys bak knappene og startlyset
{
  for(int i : lys) {
    digitalWrite(i, LOW);
  }
  digitalWrite(startlys, LOW);
}

void startposisjon_stempel() { //startposisjon for stempelet så konstruksjonen er stabil
  digitalWrite(rele[0], HIGH);
  digitalWrite(rele[1], LOW);
  digitalWrite(rele[2], HIGH);
  digitalWrite(rele[3], LOW);
}