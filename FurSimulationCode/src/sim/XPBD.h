
#include "ISimulation.h"

/* Simulation class implementing the Extended Position Based Dynamics (XPBD) approach */
class XPBD : public ISimulation
{
public:
    XPBD(Hair& h);
    ~XPBD() override;
    void update() override;
};
