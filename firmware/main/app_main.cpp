#include "billi/manager/manager.hpp"
extern "C" void app_main(){static billi::controller::Manager manager;manager.tick(0);}
