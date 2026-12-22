class Coil
{
    public:
      Coil(int g,int en);
      void turn_on();
      void update();
      void turn_on_full_power();
      void turn_off();
      void set_power(int power);
      void pulse();
       bool IS_ACTIVE;
      int Pulse_time_ms;

    private:
      enum Type{PULSE =1, TURN_ON=2, GEEN=0};
      Type soort_activatie;
      int gpio;
      int gpio_en;
      int last_state;
      int  slice;
      int  channel;
      int solenoidStartTime;
     
};