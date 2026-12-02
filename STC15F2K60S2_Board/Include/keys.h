#ifndef PROJECT_KEYS_H
#define PROJECT_KEYS_H

#define KEY_NONE 0
#define KEY_1 1
#define KEY_2 2
#define KEY_3 4
#define DEBOUNCE_MS 20
#define KEY_1_LONG 8
#define KEY_LONG_MS 1000
void keys_sample(void); /* ISR£¬½ö K1/K2/K3 */
void keys_set_long_enabled(unsigned char enabled);
unsigned char keys_take(void); /* Ö÷Ñ­»· */

#endif
