#include "SBD.h"

SBD::SBD(Hair& h) : ISimulation(h)
{}

SBD::~SBD()
{}

void SBD::update()
{
    constexpr float TimeStep = 1.0f/100.0f; // mentioned as dt
    constexpr float Damping = 0.95f; //sDamping
    constexpr float MaxStrain = 0.1f; // maximum allowable strain

    const float L0 = Vertex::L0;
    Strand* restrict str = this->hair.data();
    #pragma omp parallel firstprivate(str) default(none)
    {
        #pragma omp for schedule(static) nowait
        for(size_t s=0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for(size_t v=1 ; v < nVert; v++)
            {
                x[v].OldPosition = x[v].Position;
                // accumulate forces here
            }
        }

        #pragma omp for schedule(static) nowait
        for(size_t s=0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for(size_t v=1; v < nVert; v++)
            {
                const vec3 acceleration = x[v].Force / x[v].Mass;
                x[v].Velocity += TimeStep * acceleration;
                x[v].Position += TimeStep * x[v].Velocity;
                x[v].Force = vec3(0,0,0);
            }
        }

        #pragma omp for schedule(static) nowait
        for(size_t s=0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            for(size_t v=1; v < nVert; v++)
            {
                vec3 direction = x[v].Position - x[v-1].Position;
                float currentLength = glm::length(direction);
                float strain = (currentLength - L0) / L0;

                if (strain > MaxStrain)
                {
                    direction = glm::normalize(direction);
                    x[v].Position = x[v-1].Position + direction * (L0 * (1 + MaxStrain));
                }

                // backup x's unconstrained position
                x[v].Correction = x[v].Position - x[v-1].Position;

                // correct the position based on the strain constraint
                if (strain > MaxStrain)
                {
                    x[v].Position = x[v-1].Position + direction * (L0 * (1 + MaxStrain));
                }
            }
        }

        #pragma omp for schedule(static) nowait
        for(size_t s=0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for(size_t v=1; v < nVert; v++)
            {            
                x[v].Velocity = ((x[v].Position - x[v].OldPosition) / TimeStep);

                // correct the velocity with the correction vector computed for previous vertex
                x[v].Velocity += (v+1 >= this->hair[s].size()) ? vec3(0,0,0) : Damping * (-x[v+1].Correction / TimeStep);
            }
        }
    }
}
