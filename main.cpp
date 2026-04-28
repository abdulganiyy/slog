#include "logger.hpp"

int main(int argc, const char *argv[])
{

    slog::Logger logger;

    logger.debug("Debug");

    logger.info("info");

    logger.warn("warn");

    logger.error("error");

    logger.info("Info {} with arguments", "first_arg");

    return 0;
}