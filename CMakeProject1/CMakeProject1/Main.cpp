#include "ArHeaders.h"
#include "MyGraphics/GrEngine.h"

int main()
{
    try {
        grEngine engine;
        engine.Run();
    }
    catch (const Except_Free& e) {
        std::cerr << e.GetType() << ": " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Engine error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}