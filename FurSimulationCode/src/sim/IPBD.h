#include "ISimulation.h"

/* Simulation class implementing the Implicit Position Based Dynamics (IPBD) approach */
class IPBD : public ISimulation
{
public:
    IPBD(Hair& h);
    ~IPBD() override;
    void update() override;
};
