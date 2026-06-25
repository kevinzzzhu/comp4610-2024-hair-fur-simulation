#include "ISimulation.h"

/* Simulation class implementing the Speed Based Dynamics (SBD) approach */
class SBD : public ISimulation
{
public:
    SBD(Hair& h);
    ~SBD() override;
    void update() override;
};