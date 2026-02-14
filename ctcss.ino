// table of 256 sine values / one sine period
volatile byte sine256[256];

// table of ctcss frequencies / stored in flash memory
const float ctcssFrequencies[]  = {
                67, 69.3, 71, 71.9, 74.4, 77, 79.7, 82.5, 85.4, 88.5,
                91.5, 94.8, 97.4, 100, 103.5, 107.2, 110.9, 114.8, 118.8, 123,
                127.3, 131.8, 136.5, 141.3, 146.2, 151.4, 156.7, 159.8, 162.2, 165.5,
                167.9, 171.3, 173.8, 177.3, 179.9, 183.5, 186.2, 189.9, 192.8, 196.6,
                199.5, 203.5, 206.5, 210.7, 218.1, 225.7, 229.1, 233.6, 241.8, 250.3,
                254.1};
const int maxFrequencyIndex = 50;

int frequenceIndex = 10;
                
#define cbi(sfr, bit) (_SFR_BYTE(sfr) &= ~_BV(bit))
#define sbi(sfr, bit) (_SFR_BYTE(sfr) |= _BV(bit))

double dfreq = ctcssFrequencies[frequenceIndex];
volatile bool on_off_state = true;
 const double refclk=31372.549;  // =16MHz / 510   -- Raise this number to lower frequency
//const double refclk=31076.6;      // measured
//const double refclk=30976.6;      // measured

// variables used inside interrupt service declared as voilatile
volatile byte c4ms = 255;              // counter incremented all 4ms
volatile unsigned long phaccu;   // pahse accumulator
volatile unsigned long tword_m;  // dds tuning word m

#define DATA_PIN 5
#define STROBE_PIN 4
#define CLK_PIN 3

void setup()
{
//  Serial.begin(9600);
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(STROBE_PIN, INPUT_PULLUP);
  pinMode(DATA_PIN, INPUT_PULLUP);
  //attachInterrupt(digitalPinToInterrupt(CLK_PIN), read_shift, FALLING) ;
  pinMode(11, OUTPUT);     // pin11= PWM  output / frequency output



  generateSineWave(dfreq);

  Setup_timer2();

  // disable interrupts to avoid timing distortion
  cbi (TIMSK0,TOIE0);              // disable Timer0 !!! delay() is now not available
  sbi (TIMSK2,TOIE2);              // enable Timer2 Interrupt
  
  tword_m=pow(2,32)*dfreq/refclk;  // calulate DDS new tuning word 
  
//  PCICR |= (1 << PCIE2);    // This enables Pin Change Interrupt 2 that covers Port D.
//  PCMSK2 |= (1 << PCINT19) | (1 << PCINT20);  // This enables the interrupt for 3 of Port D.  //
  
        //EIMSK |= _BV(INT0);  //Enable INT0
     //   EIMSK |= _BV(INT1);  //Enable INT1
      //  EICRA |= _BV(ISC00|ISC01); //Trigger on falling edge  only works for INT0
       // EICRA |= _BV(ISC10|ISC11); //Trigger on falling edge  only works for INT1



}

byte  pl_tone_buffer = 0;
short  strobe_buffer = 0;
byte pl_tone = 0;
byte  strobe = 0;
byte data = 0;

//void read_shift(){
//  strobe_buffer = PIND;
//  pl_tone_buffer = pl_tone_buffer << 1 | !!(strobe_buffer & B00100000);
//}
//
//#define buf_size 100
//volatile int index=0;
//volatile byte buf[buf_size];
//
//void read_shift(){
//  buf[index] = PIND;
//  index++;
//}
//
//byte find_code(){
//  
//  byte search_buf[buf_size];
//  byte data=0;
//  memcpy(search_buf,buf,sizeof search_buf);
//  int c=0;
//  int strobe = 0;
//  for(int x=index; x>index-buf_size; x--){
//      if (x < 0){ // deal with roll over of buffer
//        c = buf_size + x;
//      } else {
//        c = x;
//      }
////      Serial.println(x);
////      Serial.println(c);
////      Serial.println();
//     // Serial.println(search_buf[c]);
//
//     if (strobe > 0){
//        
//        strobe--;
//        data = data >> 1;
//        data = data | (search_buf[c] & B00100000) << 2;
//        //Serial.println(data);
//        if (strobe == 0){
//          return data;
//        }
//      }
//      
//                          //76543210
//      if (search_buf[c] & B00010000){
//        //Serial.println(c);
//                               //76543210
//        buf[c] = 0; // reset the strobe so we don't find it again.
//        data = 0;
//        data = (search_buf[c] & B00100000) << 2;
//        strobe = 7;
//      } 
//      
//      
//    
//  }
//  Serial.println("test");
//  return data;
//}


void loop()
{
//  byte pl_tone_buffer2 = pl_tone_buffer;
//  byte strobe_buffer2 = strobe_buffer;
//  if (strobe_buffer2 & B00010000){
//    byte tx = pl_tone_buffer2 & B01000000;
//    if (tx == 0) { 
//      
//      pl_tone = pl_tone_buffer2 & 0x7F;
//      Serial.println(pl_tone);
//      if (pl_tone_buffer2 & B10000000){ // check if ctcss enabled by looking at first bit
//        on_off_state=true;
//        Setup_timer2();
//      } else {
//        digitalWrite(11, 0);
//        on_off_state = false;
//      }
//  
//      if (pl_tone > maxFrequencyIndex) {
//        pl_tone = maxFrequencyIndex;
//      }
//      
//      dfreq = ctcssFrequencies[pl_tone];
//      generateSineWave(dfreq);
//      tword_m=pow(2,32)*dfreq/refclk;
//      
//    }
//  }

  
}


//******************************************************************
// timer2 setup
// set prscaler to 1, PWM mode to phase correct PWM,  16000000/510 = 31372.55 Hz clock
void Setup_timer2() {

// Timer2 Clock Prescaler to : 1
  sbi (TCCR2B, CS20);
  cbi (TCCR2B, CS21);
  cbi (TCCR2B, CS22);

  // Timer2 PWM Mode set to Phase Correct PWM
  cbi (TCCR2A, COM2A0);  // clear Compare Match
  sbi (TCCR2A, COM2A1);

  sbi (TCCR2A, WGM20);  // Mode 1  / Phase Correct PWM
  cbi (TCCR2A, WGM21);
  cbi (TCCR2B, WGM22);
}

//******************************************************************
// Timer2 Interrupt Service at 31372,550 KHz = 32uSec
// this is the timebase REFCLOCK for the DDS generator
// FOUT = (M (REFCLK)) / (2 exp 32)
// runtime : 8 microseconds ( inclusive push and pop)
ISR(TIMER2_OVF_vect) {
  static byte icnt1 = 0;
  static byte icnt;

  phaccu=phaccu+tword_m; // soft DDS, phase accu with 32 bits
  icnt=phaccu >> 24;     // use upper 8 bits for phase accu as frequency information
                         // read value fron ROM sine table and send to PWM DAC
  if (on_off_state) {
    OCR2A=sine256[icnt];   
  } 

  if(icnt1++ == 31) {  // increment variable c4ms all ~1 milliseconds
    c4ms++;
    icnt1=0;
  }   
}

void generateSineWave(float freq) {

  float lowFreqAmplitude = 330;
  float HighFreqAmplitude = 120;
  float MidFreqAdjustPct = -.10;

  float lowBound = 0;
  float MaxUpBound = 255;

  float MinUpBound = HighFreqAmplitude/lowFreqAmplitude * MaxUpBound;

  float upBound = mapf(freq,ctcssFrequencies[0],ctcssFrequencies[maxFrequencyIndex],MinUpBound,MaxUpBound);

  // Take out mid freuencey hump in the response
  float midFrequence = (ctcssFrequencies[0] + ctcssFrequencies[maxFrequencyIndex]) / 2.0;  
  if  (freq < midFrequence) {
    upBound = (1 + mapf(freq,ctcssFrequencies[0],midFrequence,0,MidFreqAdjustPct)) * upBound;
  } else {
    upBound = (1 + mapf(freq,midFrequence,ctcssFrequencies[maxFrequencyIndex],MidFreqAdjustPct,0)) * upBound;
  }


  for (int x = 0; x <= 255; x++) {
      float sineValue = sin(mapf((float)x, 0.0, 256.0, 0.0, 2.0 * PI));
      sine256[x] = (byte)constrain((int)(mapf(sineValue, -1.0, 1.0, lowBound, upBound) + .5),0,255);
      //Serial.println(sine256[x]);
  }

}


float mapf(float x, float in_min, float in_max, float out_min, float out_max)
{
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
