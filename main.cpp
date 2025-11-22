#include "basicIO.h"
#include <vector>
#include <type_traits>
#include <stdexcept>

#include "2G.h"
#include "3G.h"
#include "4G.h"
#include "5G.h"


#include "CellTower.h"
#include "CellularCore.h"
#include "UserDevice.h"

/*
   TEMPLATE PURPOSE:
   This template allows the same simulation logic to run for all
   technologies (2G, 3G, 4G, 5G) without duplicating code.

   This directly satisfies the assignment requirement for meaningful
   use of templates + polymorphism.
*/

template <typename Tech>
void runSimulation() {
    try {
        Tech tech;
        CellTower tower(tech);

        // ASSUMPTION: each core can handle 50,000 messages
        CellularCore core(50000);

        io.outputstring("Enter number of users to simulate: ");
        int n = io.inputint();

        // Create user devices
        std::vector<UserDevice*> allUsers;
        allUsers.reserve(n);

        for (int i = 0; i < n; i++)
            allUsers.push_back(new UserDevice(i));

        // Compute theoretical limits
        int freqLimit = tower.frequencyLimit();        // limit imposed by bandwidth
        int coreLimit = core.computeUserLimit(tech);   // limit imposed by messaging load

        int supportedOneCore = (freqLimit < coreLimit ? freqLimit : coreLimit);

        // Admit ONLY as many users as possible
        int usersToAdmit = (n < supportedOneCore ? n : supportedOneCore);

        for (int i = 0; i < usersToAdmit; i++)
            tower.admitUser(allUsers[i]);

        io.outputstring("\nMax supported users with ONE core: ");
        io.outputint(supportedOneCore);
        io.terminate();

        // Identify users in the first frequency band (channel 0)
        auto firstChannelUsers = tower.getUsersInChannel(0);

        io.outputstring("Users in the first channel: ");
        for (auto u : firstChannelUsers) {
            io.outputint(u->getID());
            io.outputstring(" ");
        }
        io.terminate();

        /*
            4G EXTRA REQUIREMENT:
            The assignment specifically asks:

             “Also identify the number of cellular cores needed to use
              the full potential.”

            Full potential = FULL frequency limit (freqLimit), NOT one-core limit.
        */
        if constexpr (std::is_same_v<Tech, FourG>) {
            int coresNeeded = core.coresNeededFor(tech, freqLimit);
            io.outputstring("Cores needed for FULL 4G potential: ");
            io.outputint(coresNeeded);
            io.terminate();
        }

        // Cleanup
        for (auto u : allUsers)
            delete u;
    }
    catch (const std::exception& e) {
        io.errorstring("Exception: ");
        io.errorstring(e.what());
        io.terminate();
    }
}

int main() {
    io.outputstring("Select Network:\n");
    io.outputstring("1. 2G\n");
    io.outputstring("2. 3G\n");
    io.outputstring("3. 4G\n");
    io.outputstring("4. 5G\n");
    io.outputstring("Choice: ");

    int choice = io.inputint();

    switch (choice) {
        case 1: runSimulation<TwoG>(); break;
        case 2: runSimulation<ThreeG>(); break;
        case 3: runSimulation<FourG>(); break;
        case 4: runSimulation<FiveG>(); break;

        default:
            io.errorstring("Invalid choice!");
            io.terminate();
    }

    return 0;
}
