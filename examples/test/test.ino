#include "CommandCom.h"

// --- Hardware Platform Configuration ---
// Uncomment or define your target board
#define LGT8F328P

#ifdef LGT8F328P
    #define FW_VERSION "IO Controller rev.0.0.1 LGT8F328P"
#else
    #define FW_VERSION "IO Controller rev.0.0.1 ATMEGA328P"
#endif 


// --- Command Handler Prototypes ---
static int show_version(int argc, char *argv[]);
static int test(int argc, char *argv[]);

// --- Command Lookup Table ---
// Maps terminal text commands to your internal C++ functions.
// CRITICAL: The array MUST terminate with an empty string row!
const EXEC_TABLE exe_files[] =
{
    {"version",          show_version},
    {"test",             test},
    { "",                NULL }
};

// Instantiate the CLI manager with our custom command table
CommandCom console(exe_files);

void setup()
{
#ifdef LGT8F328P  
    // Configure system clock for LGT8F328P using an external oscillator
    sysClock(EXT_OSC);
#endif    
    Serial.begin(115200);
    
    // Print the welcome message and the active interface prompt ">"
    console.prompt(FW_VERSION);
}

void loop()
{
    // The main loop remains completely empty and non-blocked.
    // All background tasks can run here independently!
}

/**
 * @brief Asynchronous Serial hardware event.
 * Automatically triggered by the Arduino core when new bytes arrive in the buffer.
 */
void serialEvent()
{
    static char buf[100]; // Allocation buffer for incoming command string
    static int buf_ndx = 0;
    char ch;
    
    while (Serial.available() > 0)
    {
        ch = Serial.read();
        
        // Prevent buffer overflow (leave 1 byte for null-terminator)
        if (buf_ndx < 99)
           buf[buf_ndx++] = ch;
           
        // Trigger parsing on Carriage Return (0x0D) or Line Feed (0x0A)
        if(ch == 0x0D || ch == 0x0A)
        {
           buf[buf_ndx] = 0;        // Safely null-terminate the collected string
           buf_ndx = 0;             // Reset index for the next incoming command
           console.interpret(buf);  // Pass the command line to the interpreter
        }
    }
}

/**
 * @brief Command handler to display the current firmware version.
 */
static int show_version(int argc, char *argv[])
{
    Serial.println(FW_VERSION);
    return 0;
}

/**
 * @brief Command handler to control MCU digital pins on-the-fly.
 * Usage: test [pin_number] [high/low_state]
 */
static int test(int argc, char *argv[])
{
    // Validate that the user provided exactly 3 tokens (command + 2 arguments)
    if(argc != 3)
    {
       Serial.println("Usage: test pin state");
       Serial.println("For example: test 13 1  to LED on");
       Serial.println("             test 13 0  to LED off");
       return 0;
    }

    // Convert string arguments to integers
    int pin = atoi(argv[1]);
    int state = atoi(argv[2]);
    
    // Execute hardware I/O operations
    pinMode(pin, OUTPUT);
    digitalWrite(pin, state);
    
    return 0;
}




