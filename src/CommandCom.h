/***********************************************************************
 * 
 *   C O N S O L E   F U N C T I O N S
 *   Header file for the CommandCom CLI library
 * 
 ***********************************************************************/

#ifndef __COMAND_COM_H__
#define __COMAND_COM_H__

/**
 * @brief Maximum number of arguments allowed in a single command line.
 * This hard limit protects the microcontroller stack from overflow
 * and fixes the argv buffer size without using dynamic memory allocation.
 */
#define TOKENS_MAX 10

/**
 * @brief Pointer type for command handler functions.
 * Any function called via the console must return an int and accept 
 * the argument count (argc) and an array of argument strings (argv).
 * Fully matches the standard main() function signature in C/C++.
 */
typedef int (*EXE_FPTR)(int argc, char *argv[]);

/**
 * @brief Structure element for the command lookup table.
 * Maps a command name string typed in the terminal to its 
 * corresponding handler function in the microcontroller code.
 */
typedef struct _EXEC_TABLE
{
    const char *fname;     /**< Command name (e.g., "version" or "test") */
    const EXE_FPTR func;   /**< Pointer to the function executing this command */
} EXEC_TABLE;


/**
 * @brief CommandCom CLI management class.
 * Provides text string parsing and command dispatching 
 * with Zero Dynamic Memory Allocation (0 bytes on the heap).
 */
class CommandCom
{

public:
    /**
     * @brief Constructor. Accepts a pointer to a static command table.
     * @param exec_table Pointer to an array of EXEC_TABLE structures, terminated by an empty string row.
     */
    CommandCom(EXEC_TABLE *exec_table)
    {
        table = exec_table;
    }

    /**
     * @brief Virtual destructor for safe resource deallocation.
     */
    virtual ~CommandCom()
    {
    
    }

    /**
     * @brief Interactive parsing and execution of a command string.
     * Human-to-Machine mode. Automatically processes the system "list" command,
     * outputs newlines, and prints the prompt symbol ">" for convenient terminal operation.
     * @param buf Pointer to the buffer containing the raw input string. The buffer is modified in-place!
     */
    void interpret(char *buf);

    /**
     * @brief Direct parsing and execution without interface output formatting.
     * Machine-to-Machine mode. Ideal for automated control where commands 
     * are sent by external software (Python scripts, C# GUI apps, etc.).
     * @param buf Pointer to the buffer containing the raw input string. The buffer is modified in-place!
     */
    void execute(char *buf);

    /**
     * @brief Outputs a welcome message and the command prompt line.
     * Typically called once inside the setup() block after Serial port initialization.
     * @param buf Welcome text (e.g., firmware name and version version).
     */
    void prompt(char *buf);

protected:

private:
    EXEC_TABLE *table; /**< Pointer to the internal registered command table of the device */

};

#endif // __COMAND_COM_H__
