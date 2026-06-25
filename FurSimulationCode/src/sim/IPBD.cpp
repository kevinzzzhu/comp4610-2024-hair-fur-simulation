#include "IPBD.h"
#include <vector>
#include <glm/glm.hpp>

IPBD::IPBD(Hair& h) : ISimulation(h)
{}

IPBD::~IPBD()
{}

void IPBD::update()
{
    constexpr float TimeStep = 1.0f/100.0f; // mentioned as dt
    constexpr float Damping = 0.95f; //sDamping
    constexpr int Iterations = 10; // Number of solver iterations

    const float L0 = Vertex::L0;
    Strand* restrict str = this->hair.data();
    #pragma omp parallel firstprivate(str) default(none)
    {
        #pragma omp for schedule(static) nowait
        for(size_t s = 0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for(size_t v = 1; v < nVert; v++)
            {
                x[v].OldPosition = x[v].Position;
                // Apply damping to velocities
                x[v].Velocity *= Damping;
            }
        }

        for (int iter = 0; iter < Iterations; iter++)
        {
            #pragma omp for schedule(static) nowait
            for(size_t s = 0; s < this->hair.size(); s++)
            {
                const size_t nVert = str[s].size();
                Vertex* restrict x = str[s].data();

                // Avoid vectorization here, due to v-1 dependency
                for(size_t v = 1; v < nVert; v++)
                {
                    vec3 direction = x[v].Position - x[v-1].Position;
                    float length = glm::length(direction);
                    direction = glm::normalize(direction);

                    float delta = (length - L0);
                    vec3 correction = direction * (delta * 0.5f);

                    x[v-1].Position += correction;
                    x[v].Position -= correction;
                }
            }
        }

        #pragma omp for schedule(static) nowait
        for(size_t s = 0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for(size_t v = 1; v < nVert; v++)
            {
                x[v].Velocity = (x[v].Position - x[v].OldPosition) / TimeStep;
            }
        }
    }
}