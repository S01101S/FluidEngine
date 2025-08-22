#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

struct CirclePhysics
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    float radius;
    float mass;
};

struct BoxPhysics
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Vector2f size;
    float mass;
};


int main()
{
    const float windowWidth = 800.f;
    const float windowHeight = 600.f;
    const float gravity = 981.f;

    std::random_device rd;
    std::mt19937 engine(rd());

    std::uniform_real_distribution<float> distribution(-300.0f, 300.0f);

    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Physics Engine");
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);

    std::vector<CirclePhysics> ballList;
    std::vector<sf::CircleShape> ballShape;

    std::vector<BoxPhysics> boxList;
    std::vector<sf::RectangleShape> boxShape;

    sf::Clock clock;
    float dt = 1.0f / 60.f;
    int grabbedBallIndex = -1;
    sf::Vector2f lastFramePosition(0.f, 0.f);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2f mousePosition(event.mouseButton.x, event.mouseButton.y);

                    for (int i=0; i<ballList.size(); i++)
                    {
                        float dx = mousePosition.x - ballList[i].position.x;
                        float dy = mousePosition.y - ballList[i].position.y;

                        if (((dx * dx) + (dy * dy)) < ballList[i].radius * ballList[i].radius)
                        {
                            grabbedBallIndex = i;
                            lastFramePosition = ballList[grabbedBallIndex].position;
                            break;
                        }
                    }
                }

                if (event.mouseButton.button == sf::Mouse::Right)
                {
                    sf::Vector2f mousePosition(event.mouseButton.x, event.mouseButton.y);

                    if (mousePosition.x > windowWidth/2)
                    {
                        CirclePhysics newBall;
                        float randomNumber = distribution(engine);
                        newBall.radius = 25.f;
                        newBall.position = sf::Vector2f(mousePosition.x, mousePosition.y);
                        newBall.velocity = sf::Vector2f(randomNumber, 0.f);
                        newBall.mass = newBall.radius * newBall.radius;
                        ballList.push_back(newBall);

                        sf::CircleShape newBallShape(newBall.radius);
                        newBallShape.setFillColor(sf::Color::Cyan);
                        newBallShape.setOrigin(newBall.radius, newBall.radius);
                        ballShape.push_back(newBallShape);
                    }
                    else if (mousePosition.x < windowWidth/2)
                    {
                        BoxPhysics newBox;
                        float randomNumber = distribution(engine);
                        newBox.size = sf::Vector2f(80.f, 50.f);
                        newBox.position = sf::Vector2f(mousePosition.x, mousePosition.y);
                        newBox.velocity = sf::Vector2f(randomNumber, 0.f);
                        newBox.mass = newBox.size.x * newBox.size.y;
                        boxList.push_back(newBox);

                        sf::RectangleShape newBoxShape(newBox.size);
                        newBoxShape.setFillColor(sf::Color::Red);
                        newBoxShape.setOrigin(newBox.size.x /2.f, newBox.size.y / 2.f);
                        boxShape.push_back(newBoxShape);

                    }
                }
            }



            if (event.type == sf::Event::MouseButtonReleased)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    if (grabbedBallIndex != -1)
                    {
                        sf::Vector2f throwVelocity = ballList[grabbedBallIndex].position - lastFramePosition;
                        ballList[grabbedBallIndex].velocity = throwVelocity / dt;
                        grabbedBallIndex = -1;
                    }
                }
            }
        }

        if (grabbedBallIndex != -1)
        {
            lastFramePosition = ballList[grabbedBallIndex].position;
            sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
            ballList[grabbedBallIndex].position = sf::Vector2f(mousePosition.x, mousePosition.y);
            ballList[grabbedBallIndex].velocity = sf::Vector2f(0.f, 0.f);
        }

        for (int i=0; i<ballList.size(); i++)
        {
            ballList[i].velocity.y += gravity * dt;
            ballList[i].position += ballList[i].velocity * dt;
        }

        for (int i=0; i<boxList.size(); i++)
        {
            boxList[i].velocity.y += gravity * dt;
            boxList[i].position += boxList[i].velocity * dt;
        }


        int subSteps = 8;
        for (int k=0; k<subSteps; k++)
        {
            for (int i=0; i<ballList.size(); i++)
            {
                if (ballList[i].position.y + ballList[i].radius > windowHeight)
                {
                    ballList[i].position.y = windowHeight - ballList[i].radius;
                    ballList[i].velocity.y *= -0.75f;
                }

                if (ballList[i].position.y - ballList[i].radius < 0)
                {
                    ballList[i].position.y = ballList[i].radius;
                    ballList[i].velocity.y *= -0.75f;
                }

                if (ballList[i].position.x - ballList[i].radius < 0)
                {
                    ballList[i].position.x = ballList[i].radius;
                    ballList[i].velocity.x *= -0.75f;
                }

                if (ballList[i].position.x + ballList[i].radius > windowWidth)
                {
                    ballList[i].position.x = windowWidth - ballList[i].radius;
                    ballList[i].velocity.x *= -0.75f;
                }
            }

            for (int i=0; i<boxList.size(); i++)
            {
                BoxPhysics& currentBox = boxList[i];

                float currentBoxLeft = currentBox.position.x - currentBox.size.x / 2.0f;
                float currentBoxRight = currentBox.position.x + currentBox.size.x / 2.0f;
                float currentBoxTop = currentBox.position.y - currentBox.size.y / 2.0f;
                float currentBoxBottom = currentBox.position.y + currentBox.size.y / 2.0f;

                if(currentBoxBottom > windowHeight)
                {
                    currentBox.position.y = windowHeight - (currentBox.size.y / 2.0f);
                    currentBox.velocity.y *= -0.75f;
                }

                if(currentBoxRight > windowWidth)
                {
                    currentBox.position.x = windowWidth - (currentBox.size.x / 2.0f);
                    currentBox.velocity.x *= -0.75f;
                }

                if(currentBoxTop < 0)
                {
                    currentBox.position.y = (currentBox.size.y / 2.0f);
                    currentBox.velocity.y *= -0.75f;
                }

                if(currentBoxLeft < 0)
                {
                    currentBox.position.x = (currentBox.size.x / 2.0f);
                    currentBox.velocity.x *= -0.75f;
                }

            }


            for (int i=0; i<ballList.size(); i++)
            {
                for (int j=i+1; j<ballList.size(); j++)
                {
                    float dx = ballList[i].position.x - ballList[j].position.x;
                    float dy = ballList[i].position.y - ballList[j].position.y;
                    float sumOfRadii = ballList[i].radius + ballList[j].radius;
                    float distanceSquared = (dx * dx) + (dy * dy);
                    float radiusSquared = sumOfRadii * sumOfRadii;
                    if (distanceSquared < radiusSquared)
                    {
                        float distance = sqrt(distanceSquared);
                        float overLapDistance = sumOfRadii - distance;
                        float normalX = dx / distance;
                        float normalY = dy / distance;
                        float speedOfBallINormal = (ballList[i].velocity.x * normalX) + (ballList[i].velocity.y * normalY);
                        float speedOfBallJNormal = (ballList[j].velocity.x * normalX) + (ballList[j].velocity.y * normalY);
                        float newVelocity1 = (speedOfBallINormal * (ballList[i].mass - ballList[j].mass) + 2 * ballList[j].mass * speedOfBallJNormal) / (ballList[i].mass + ballList[j].mass);
                        float newVelocity2 = (speedOfBallJNormal * (ballList[j].mass - ballList[i].mass) + 2 * ballList[i].mass * speedOfBallINormal) / (ballList[i].mass + ballList[j].mass);
                        float changeInSpeedBallI = newVelocity1 - speedOfBallINormal;
                        float changeInSpeedBallJ = newVelocity2 - speedOfBallJNormal;


                        if (speedOfBallINormal - speedOfBallJNormal < 0)
                        {
                            ballList[i].position.x -= normalX * (overLapDistance / 2.0f);
                            ballList[i].position.y -= normalY * (overLapDistance / 2.0f);
                            ballList[j].position.x += normalX * (overLapDistance / 2.0f);
                            ballList[j].position.y += normalY * (overLapDistance / 2.0f);

                            ballList[i].velocity.x += changeInSpeedBallI * normalX;
                            ballList[i].velocity.y += changeInSpeedBallI * normalY;

                            ballList[j].velocity.x += changeInSpeedBallJ * normalX;
                            ballList[j].velocity.y += changeInSpeedBallJ * normalY;
                        }
                    }
                }
            }

            for (int i=0; i<boxList.size(); i++)
            {
                for (int j=i+1; j<boxList.size(); j++)
                {
                    BoxPhysics& boxA = boxList[i];
                    BoxPhysics& boxB = boxList[j];

                    float normalX = 0.f;
                    float normalY = 0.f;

                    float boxALeft = boxA.position.x - boxA.size.x / 2.0f;
                    float boxARight = boxA.position.x + boxA.size.x / 2.0f;
                    float boxATop = boxA.position.y - boxA.size.y / 2.0f;
                    float boxABottom = boxA.position.y + boxA.size.y / 2.0f;

                    float boxBLeft = boxB.position.x - boxB.size.x / 2.0f;
                    float boxBRight = boxB.position.x + boxB.size.x / 2.0f;
                    float boxBTop = boxB.position.y - boxB.size.y / 2.0f;
                    float boxBBottom = boxB.position.y + boxB.size.y / 2.0f;
                    float speedOfNormalBoxA;
                    float speedOfNormalBoxB;
                    float newVelocityBoxA;
                    float newVelocityBoxB;

                    if (boxARight > boxBLeft && boxALeft < boxBRight && boxABottom > boxBTop && boxATop < boxBBottom)
                    {
                        float overlapX = std::min(boxARight, boxBRight) - std::max(boxALeft, boxBLeft);
                        float overlapY = std::min(boxABottom, boxBBottom) - std::max(boxATop, boxBTop);

                        if (overlapX < overlapY)
                        {
                            if (boxA.position.x < boxB.position.x)
                            {
                                boxA.position.x -= overlapX / 2.0f;
                                boxB.position.x += overlapX / 2.0f;
                                normalX = -1.0f;
                            }
                            else
                            {
                                boxA.position.x += overlapX / 2.0f;
                                boxB.position.x -= overlapX / 2.0f;
                                normalX = 1.0f;
                            }
                        }
                        else
                        {
                            if (boxA.position.y < boxB.position.y)
                            {
                                boxA.position.y -= overlapY / 2.0f;
                                boxB.position.y += overlapY / 2.0f;
                                normalY = -1.0f;
                            }
                            else
                            {
                                boxA.position.y += overlapY / 2.0f;
                                boxB.position.y -= overlapY / 2.0f;
                                normalY = 1.0f;
                            }
                        }

                        speedOfNormalBoxA = (boxA.velocity.x * normalX) + (boxA.velocity.y * normalY);
                        speedOfNormalBoxB = (boxB.velocity.x * normalX) + (boxB.velocity.y * normalY);
                        newVelocityBoxA = (speedOfNormalBoxA * (boxA.mass - boxB.mass) + 2 * boxB.mass * speedOfNormalBoxB) / (boxA.mass + boxB.mass);
                        newVelocityBoxB = (speedOfNormalBoxB * (boxB.mass - boxA.mass) + 2 * boxA.mass * speedOfNormalBoxA) / (boxA.mass + boxB.mass);
                        float changeInBoxAVelocity = newVelocityBoxA - speedOfNormalBoxA;
                        float changeInBoxBVelocity = newVelocityBoxB - speedOfNormalBoxB;

                        boxA.velocity.x +=  changeInBoxAVelocity * normalX;
                        boxA.velocity.y +=  changeInBoxAVelocity * normalY;
                        boxB.velocity.x +=  changeInBoxBVelocity * normalX;
                        boxB.velocity.y +=  changeInBoxBVelocity * normalY;

                    }
                }
            }

            for (int i=0; i<ballList.size(); i++)
            {
                for (int j=0; j<boxList.size(); j++)
                {
                    BoxPhysics& currentBox = boxList[j];
                    CirclePhysics& currentCircle = ballList[i];

                    float currentBoxTop = currentBox.position.y - currentBox.size.y / 2.0f;
                    float currentBoxBottom = currentBox.position.y + currentBox.size.y / 2.0f;
                    float currentBoxLeft = currentBox.position.x - currentBox.size.x / 2.0f;
                    float currentBoxRight = currentBox.position.x + currentBox.size.x / 2.0f;

                    float closetX = std::max(currentBoxLeft, std::min(currentCircle.position.x, currentBoxRight));
                    float closetY = std::max(currentBoxTop, std::min(currentCircle.position.y, currentBoxBottom));

                    float dx = currentCircle.position.x - closetX;
                    float dy = currentCircle.position.y - closetY;
                    float distanceSquared = (dx * dx) + (dy * dy);
                    float radiiSquared = (currentCircle.radius * currentCircle.radius);

                    if (distanceSquared < radiiSquared)
                    {
                        float distance = sqrt(distanceSquared);
                        float normalX = 0.f;
                        float normalY = 0.f;


                        if (distance != 0.f)
                        {
                            normalX = dx / distance;
                            normalY = dy / distance;
                            float overlapDistance = currentCircle.radius - distance;

                            currentCircle.position.x += normalX * (overlapDistance / 2.f);
                            currentCircle.position.y += normalY * (overlapDistance / 2.f);
                            currentBox.position.x -= normalX * (overlapDistance / 2.f);
                            currentBox.position.y -= normalY * (overlapDistance / 2.f);

                            float speedOfCirlceNormal = (currentCircle.velocity.x * normalX) + (currentCircle.velocity.y * normalY);
                            float speedOfNormalBox = (currentBox.velocity.x * normalX) + (currentBox.velocity.y * normalY);
                            float newVelocityCircle = (speedOfCirlceNormal * (currentCircle.mass - currentBox.mass) + 2 * currentBox.mass * speedOfNormalBox) / (currentCircle.mass + currentBox.mass);
                            float newVelocityBox = (speedOfNormalBox * (currentBox.mass - currentCircle.mass) + 2 * currentCircle.mass * speedOfCirlceNormal) / (currentBox.mass + currentCircle.mass);
                            float changeInSpeedCircle = newVelocityCircle - speedOfCirlceNormal;
                            float changeInSpeedBox = newVelocityBox - speedOfNormalBox;

                            currentCircle.velocity.x += changeInSpeedCircle * normalX;
                            currentCircle.velocity.y += changeInSpeedCircle * normalY;

                            currentBox.velocity.x += changeInSpeedBox * normalX;
                            currentBox.velocity.y += changeInSpeedBox * normalY;
                        }
                    }
                }
            }

        }




        for (int i=0; i<ballShape.size(); i++)
        {
            ballShape[i].setPosition(ballList[i].position);
        }

        for (int i=0; i<boxShape.size(); i++)
        {
            boxShape[i].setPosition(boxList[i].position);
        }



        window.clear(sf::Color::Black);

        for (const auto& shape: ballShape)
        {
            window.draw(shape);
        }

        for (const auto& shape: boxShape)
        {
            window.draw(shape);
        }
        window.display();
    }

    return 0;






}
