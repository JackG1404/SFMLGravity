#include <SFML/Graphics.hpp>
#include <iostream>

const double gravity = 5.0;
const double timeStep = 1.0 / 60.0;
double velocityY = 0.0;
double velocityX = 12.0;

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1200, 600 }), "SFML Gravity");
	sf::CircleShape circle(20);
    circle.setPosition({ 100, 300 });

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePress->button == sf::Mouse::Button::Left)
                {
                    velocityY = -40.0; // Apply upward velocity on click
                    std::cout << "Boioioioioioiinggggg\n";
                }
            }
        }
        

        window.clear(sf::Color::Black);
        if (circle.getPosition().y < 560)
        {
            velocityY += gravity * timeStep;
		    circle.move({ static_cast<float>(velocityX * timeStep), static_cast<float>(velocityY * timeStep) });
        }
        else if(circle.getPosition().y >= 560 && velocityY > 0 )
        {
			velocityY = -velocityY * 0.8; // Simulate a bounce with some energy loss
            circle.move({ static_cast<float>(velocityX * timeStep), static_cast<float>(velocityY * timeStep) });
            circle.setPosition({ circle.getPosition().x, 559 });
            if (velocityY > -5)
            {
                velocityY = 0;
            }

			std::cout << "Bounce! VelocityY: " << velocityY << std::endl;
        }
        if (circle.getPosition().x >= 1160 && velocityX > 0 || circle.getPosition().x <= 0 && velocityX < 0)
        {
            velocityX = -velocityX * 0.8;

            if (circle.getPosition().x >= 1160)
            {
                circle.setPosition({ 1159, circle.getPosition().y });
            }
            else
            {
                circle.setPosition({ 1, circle.getPosition().y });
            }
        }
        
		
		window.draw(circle);
        window.display();
		
    }

    return 0;
}
