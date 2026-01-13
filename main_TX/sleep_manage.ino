#include "pinsTX.h"

#define uS_TO_S_FACTOR 1000000ULL
#define SECONDS 60ULL
#define MINUTES 60ULL

void configure_sleep(){
  esp_sleep_enable_timer_wakeup(
    30 * MINUTES * SECONDS * uS_TO_S_FACTOR
  );
  // esp_sleep_enable_ext0_wakeup(GPIO_NUM_2, 0);
}
