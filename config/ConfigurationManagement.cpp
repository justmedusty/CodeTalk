//
// Created by dustyn on 12/18/26.
//

#include "ConfigurationManagement.h"

#include <filesystem>


#include <fstream>
#include <string>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <pwd.h>
#endif


void ConfigurationManagement::getHomeDirectory() {

}
