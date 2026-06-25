#include "XPBD.h"

XPBD::XPBD(Hair& h) : ISimulation(h)
{}

XPBD::~XPBD()
{}

void XPBD::update()
{
    constexpr float TimeStep = 1.0f / 100.0f; // mentioned as dt
    constexpr float Damping = 0.95f; //sDamping
    constexpr float Compliance = 0.0001f; // compliance parameter

    const float L0 = Vertex::L0;
    Strand* restrict str = this->hair.data();
    #pragma omp parallel firstprivate(str) default(none)
    {
        #pragma omp for schedule(static) nowait
        for (size_t s = 0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for (size_t v = 1 ; v < nVert; v++)
            {
                x[v].OldPosition = x[v].Position;
               
            }
        }

        #pragma omp for schedule(static) nowait
        for (size_t s = 0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for (size_t v = 1; v < nVert; v++)
            {
                const vec3 acceleration = x[v].Force / x[v].Mass;
                x[v].Velocity += TimeStep * acceleration;
                x[v].Position += TimeStep * x[v].Velocity;
                x[v].Force = vec3(0,0,0);
            }
        }

        #pragma omp for schedule(static) nowait
        for (size_t s = 0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            // avoid vectorization here, due to v-1 dependency, else cause glitches when compiled with icpc, also see comment in FTL::update()
            //        #pragma omp simd aligned(x:Alignment)
            //        #pragma vector aligned
            for (size_t v = 1; v < nVert; v++)
            {
                // solve constraints
                vec3 direction = x[v].Position - x[v-1].Position;
                float currentLength = glm::length(direction);
                direction = glm::normalize(direction);

                // backup x's unconstrained position
                x[v].Correction = x[v].Position;

                // Calculate constraint correction with compliance
                float C = currentLength - L0;
                float alpha = Compliance / (TimeStep * TimeStep);
                float deltaLambda = -C / (1.0f + alpha);

                vec3 correction = deltaLambda * direction;

                // constraint the new position of vertex x on a sphere of radius L0 around previous vertex
                x[v].Position += correction;

                // correction vector for satisfying the constraint
                x[v].Correction = correction;
                // end solve constraint
            }
        }

        #pragma omp for schedule(static) nowait
        for (size_t s = 0; s < this->hair.size(); s++)
        {
            const size_t nVert = str[s].size();
            Vertex* restrict x = str[s].data();

            #pragma omp simd aligned(x:Alignment)
            for (size_t v = 1; v < nVert; v++)
            {
                x[v].Velocity = ((x[v].Position - x[v].OldPosition) / TimeStep);

                // correct the velocity with the correction vector computed for previous vertex
                // obviously this is not possible for the last particle, so add 0 in this case
                x[v].Velocity += (v + 1 >= this->hair[v].size()) ? vec3(0, 0, 0) : Damping * (-x[v + 1].Correction / TimeStep);


            }
        }
    }
}