#include <rinyTenderer/_structs.h>
#include <stb_image.h>


/**
 * @brief : Loads an image from a file
 * @param FILE_PATH : The file to read from
 * @return : Whether it is success
 * @warning : Allocates memory
 */
JUST_API bool terminalLoadImageFromFile(TerminalImage* IMAGE, const char* FILE_PATH);

/**
 * @brief : Loads an image from a memory
 * @param DATA : pointer to the data of the memory
 * @return : Whether it is success
 * @warning : Allocates memory
 */
JUST_API bool terminalLoadImageFromMemory(TerminalImage* IMAGE, const uint8_t* DATA, size_t HEIGHT, size_t WIDTH);

/**
 * @brief : Gets the color from the image nearest to the given uv coordinates
 * @param U, V : The UV coords
 * @param WRAP : Whether to wrap
 * @return : The RGBA color sampled from image
*/
JUST_API RGBAcolor terminalImageSampleNearest(const TerminalImage* IMAGE, float U, float V, bool WRAP);

/**
 * @brief : Gets the color from the image averaged from the uv bounding box
 * @param U0, V0 : The UV coords of top left
 * @param U1, V1 : The UV coords of bottom right
 * @return : The RGBA color sampled from image
 */
JUST_API RGBAcolor terminalImageSampleBox(const TerminalImage* IMAGE, float U0, float V0, float U1, float V1);

/**
 * @brief : Unloads and frees the memory of an image
 * @param IMAGE : The image to be unloaded
 */
JUST_API void terminalUnloadImage(TerminalImage* IMAGE);
