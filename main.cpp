#include <iostream>
#include <random>
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

struct Particle
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Vector2f force;
    float pressure;
    float radius;
    float density;
    float mass;
};

int main()
{
    const float windowHeight = 400.f;
    const float windowWidth = 400.f;
    const float gravity = 981.f;
    const float dt = 1.0f / 60.f;
    const float smoothingRadius = 25.f;
    const float smoothingRadiusSquared = smoothingRadius * smoothingRadius;
    const float pi = 3.14159265359f;
    const float poly6 = 4.0f / (pi * pow(smoothingRadius, 8));
    const float particleMass = 12.f;
    const float spikyGradient = -30.f / (pi * pow(smoothingRadius, 5));
    const float stiffness = 1500.f;
    const float restDensity = 100.f;
    const float viscosity = 250.0f;
    const float viscosityConstant = 45.f / (pi * pow(smoothingRadius, 6));

    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Physics Engine");
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);

    std::vector<Particle> liquid;
    std::vector<sf::CircleShape> liquidShapes;

    int particleGridRow = 30;
    int particleGridCol = 30;
    float spacing = 5.f;
    sf::Vector2f startingPosition(25.f, 25.f);

    for (int i = 0; i < particleGridCol; i++)
    {
        for (int j = 0; j < particleGridRow; j++)
        {
            Particle newParticle;
            newParticle.radius = 2.f;
            newParticle.position.x = startingPosition.x + j * spacing;
            newParticle.position.y = startingPosition.y + i * spacing;
            newParticle.velocity = sf::Vector2f(0.f, 0.f);
            newParticle.mass = particleMass;
            newParticle.pressure = 0.f;

            liquid.push_back(newParticle);

            sf::CircleShape newParticleShape(newParticle.radius);
            newParticleShape.setOrigin(newParticle.radius, newParticle.radius);
            newParticleShape.setFillColor(sf::Color::Cyan);
            liquidShapes.push_back(newParticleShape);
        }
    }

    float cellSize = 30.f;
    int gridCols = static_cast<int>(windowWidth / cellSize);
    int gridRows = static_cast<int>(windowHeight / cellSize);
    int numCells = gridCols * gridRows;
    std::vector<std::vector<Particle*>> spatialGrid(numCells);

    while (window.isOpen())
    {

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        int subStep = 8;
        float subDt = dt / subStep;

        for (int k = 0; k < subStep; k++)
        {
            for (auto& cell : spatialGrid)
            {
                cell.clear();
            }

            for (int i = 0; i < liquid.size(); i++)
            {
                Particle& liquidParticle = liquid[i];
                int cellX = static_cast<int>(liquidParticle.position.x / cellSize);
                int cellY = static_cast<int>(liquidParticle.position.y / cellSize);
                int particleIndex = cellY * gridCols + cellX;
                if (particleIndex >= 0 && particleIndex < numCells)
                {
                    spatialGrid[particleIndex].push_back(&liquidParticle);
                }
            }

            for (int i = 0; i < liquid.size(); i++)
            {
                Particle& liquidParticle = liquid[i];
                liquidParticle.density = 0.f;

                int cellX = static_cast<int>(liquidParticle.position.x / cellSize);
                int cellY = static_cast<int>(liquidParticle.position.y / cellSize);

                for (int y = cellY - 1; y <= cellY + 1; y++)
                {
                    for (int x = cellX - 1; x <= cellX + 1; x++)
                    {
                        if (y >= 0 && y < gridRows && x >= 0 && x < gridCols)
                        {
                            int neighbourIndex = y * gridCols + x;

                            for (Particle* neighbourParticle : spatialGrid[neighbourIndex])
                            {
                                if (&liquidParticle == neighbourParticle) continue;

                                float dx = liquidParticle.position.x - neighbourParticle->position.x;
                                float dy = liquidParticle.position.y - neighbourParticle->position.y;
                                float distanceSquared = (dx * dx) + (dy * dy);

                                if (distanceSquared < smoothingRadiusSquared) {
                                    float leftHandSide = pow((smoothingRadiusSquared - distanceSquared), 3);
                                    float poly6Calculation = poly6 * leftHandSide;
                                    liquidParticle.density += neighbourParticle->mass * poly6Calculation;
                                }
                            }
                        }
                    }
                }

                if (i == 50)
                {
                    std::cout << "particle 50 density: " << liquidParticle.density << std::endl;
                }
            }

            for (int i = 0; i < liquid.size(); i++)
            {
                liquid[i].pressure = stiffness * (liquid[i].density - restDensity);
                if (liquid[i].pressure < 0) liquid[i].pressure = 0;
            }

            for (int i = 0; i < liquid.size(); i++)
            {
                Particle& liquidParticle = liquid[i];
                liquidParticle.force = sf::Vector2f(0.f, 0.f);

                int cellX = static_cast<int>(liquidParticle.position.x / cellSize);
                int cellY = static_cast<int>(liquidParticle.position.y / cellSize);

                for (int y = cellY - 1; y <= cellY + 1; y++)
                {

                    for (int x = cellX - 1; x <= cellX + 1; x++)
                    {
                        if (x >= 0 && x < gridCols && y >= 0 && y < gridRows)
                        {
                            int neighbourIndex = y * gridCols + x;
                            for (Particle* neighbourParticle : spatialGrid[neighbourIndex])
                            {
                                if (&liquidParticle == neighbourParticle)
                                {
                                   continue;
                                }
                                float dx = liquidParticle.position.x - neighbourParticle->position.x;
                                float dy = liquidParticle.position.y - neighbourParticle->position.y;
                                float distanceSquared = (dx * dx) + (dy * dy);
                                float distance = sqrt(distanceSquared);
                                float normalX = dx / distance;
                                float normalY = dy / distance;

                                if (distanceSquared < smoothingRadiusSquared)
                                {
                                    float pressureTerm = (liquidParticle.pressure + neighbourParticle->pressure) / (2.f * neighbourParticle->density);
                                    float gradientTerm = spikyGradient * pow((smoothingRadius - distance), 2);
                                    float forceMagnitude = neighbourParticle->mass * pressureTerm * gradientTerm;

                                    sf::Vector2f forceVector(forceMagnitude * normalX, forceMagnitude * normalY);
                                    liquidParticle.force += forceVector;
                                    neighbourParticle->force -= forceVector;

                                    sf::Vector2f changeInVelocity = neighbourParticle->velocity - liquidParticle.velocity;
                                    float kernelInfluence = viscosityConstant * (smoothingRadius - distance);
                                    sf::Vector2f viscosityForce = viscosity * changeInVelocity * (neighbourParticle->mass / neighbourParticle->density) * kernelInfluence;

                                    liquidParticle.force += viscosityForce;
                                    neighbourParticle->force -= viscosityForce;
                                    }
                            }
                        }
                    }
                }
            }

            for (int i = 0; i < liquid.size(); i++)
            {
                sf::Vector2f gravityForce(0.f, gravity * liquid[i].mass);
                sf::Vector2f totalForce = liquid[i].force + gravityForce;
                sf::Vector2f acceleration = totalForce / liquid[i].mass;
                liquid[i].velocity += acceleration * subDt;
                liquid[i].position += liquid[i].velocity * subDt;
            }

            for (auto& particle : liquid)
            {
                if (particle.position.x + particle.radius > windowWidth)
                {
                    particle.position.x = windowWidth - particle.radius;
                    particle.velocity.x *= -0.5f;
                }
                else if (particle.position.x - particle.radius < 0)
                {
                    particle.position.x = particle.radius;
                    particle.velocity.x *= -0.5f;
                }

                if (particle.position.y + particle.radius > windowHeight)
                {
                    particle.position.y = windowHeight - particle.radius;
                    particle.velocity.y *= -0.5f;
                }
                else if (particle.position.y - particle.radius < 0)
                {
                    particle.position.y = particle.radius;
                    particle.velocity.y *= -0.5f;
                }
            }
        }

        for (int i = 0; i < liquidShapes.size(); i++)
        {
            liquidShapes[i].setPosition(liquid[i].position);
        }

        window.clear(sf::Color::Black);
        for (const auto& shape : liquidShapes)
        {
            window.draw(shape);
        }
        window.display();
    }

    return 0;
}
