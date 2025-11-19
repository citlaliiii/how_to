

#include <iostream>
#include<SFML/Graphics.hpp>
#include<string>
#include<random>
using namespace std;
float random(float pre= 3, float end = 5) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(pre,end);
	return dis(gen);
} 

void osu(){
	sf::RenderWindow window(sf::VideoMode(sf::Vector2u(1200, 800)), "osu");
	sf::CircleShape circ(20);
	circ.setOrigin(sf::Vector2f(circ.getGlobalBounds().size.x / 2.f, circ.getGlobalBounds().size.y / 2.f));
	circ.setPosition({500, 500});  
	auto [xcirc, ycirc] = circ.getPosition();
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> disx(100, window.getSize().x-circ.getRadius());
	std::uniform_int_distribution<> disy(100, window.getSize().y - circ.getRadius());
	bool gamestart = false;
	float deltatime = 0;
	float totaltime = 0;
	int totalpoint = 0;
	cout << "_____________________PRESS TAB TO START____________________\n";
	sf::Clock clock;
	while (window.isOpen())
	{
		while (auto event = window.pollEvent())
		{
			if (event->getIf<sf::Event::Closed>())
				window.close();
			else if (auto e = event->getIf<sf::Event::Resized>())
			{
				cout << "New width : " << e->size.x<< endl;
				cout << "New height : " << e->size.y << endl;
				window.setView(sf::View(sf::FloatRect(sf::Vector2f(0, 0), sf::Vector2f(e->size.x, e->size.y))));
			}

			//KEYBOARD EVENT
			if (auto key = event->getIf<sf::Event::KeyPressed>())
			{
				if (key->code == sf::Keyboard::Key::Tab)
				{
					if (gamestart == false)
						cout << "restarting......\n";
					else
						cout << "game start!!!!!!";
					gamestart = true;
				}
				else if (key->code == sf::Keyboard::Key::Escape)
				{
					cout << "game out!" << endl;
					cout << "thanh tich cua ban la: " << totalpoint  <<" qua tren moi giay!\n";
					gamestart = false;
				}
			}
			//MOUSE EVENT 
			if (auto xmouse = event->getIf<sf::Event::MouseButtonPressed>())
			{
				if (xmouse->button == sf::Mouse::Button::Left&&gamestart==true)
				{
					float r = circ.getRadius();
					auto [x, y] = xmouse->position; 
					if ((x-xcirc)*(x-xcirc )+ (y-ycirc )* (y-ycirc)<=r*r)
					
					{	
						totalpoint++;
						circ.setFillColor(sf::Color::Black);
					}

				}
			}
		}
		if (gamestart)
		{	
			totaltime += deltatime;
			deltatime += clock.restart().asSeconds();
			if (deltatime >=2)
			{
				circ.setFillColor(sf::Color::Red);
				circ.setPosition(sf::Vector2f(disx(gen), disy(gen)));
				xcirc= circ.getPosition().x;
				ycirc = circ.getPosition().y;
				
				deltatime = 0;
			}
		}
		window.clear(sf::Color::Black);
		window.draw(circ);
		window.display();
	}
	
}


void press_flex(float pre_time = 3,float end_time = 5) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(pre_time, end_time);
	sf::RenderWindow window(sf::VideoMode({ 1200,800 }), "press_flex");
	sf::RectangleShape rect({ 1200,800 });
	sf::Clock clock;
	float time = 0;
	bool gamestart = false;
	cout << "____________NHAN TAB DE BAT DAU!!!____________"
		<< "\n----------------------------------------------\n";
	while (window.isOpen())
	{

			if (gamestart)
			{
				if (clock.getElapsedTime().asSeconds() >= time)
				{
					rect.setFillColor(sf::Color::White);
					clock.restart();
				}
			}
			while (std::optional e = window.pollEvent())
			{

				if (e->getIf<sf::Event::Closed>())
					window.close();

				else if (auto event = e->getIf<sf::Event::Resized>())
				{
					
					rect.setSize(sf::Vector2f(event->size.x, event->size.y));
					cout << "_____________________________\n"
						<< "New width : " << event->size.x << endl
						<< "New height: " << event->size.y << endl;
					sf::FloatRect view(sf::Vector2f(0, 0), sf::Vector2f(event->size.x, event->size.y));
					window.setView(sf::View(view));
				}
				//MOUSE EVENT

				if (auto mouse = e->getIf<sf::Event::MouseButtonPressed>())
				{
					if (mouse->button == sf::Mouse::Button::Left&&gamestart == true)
					{
						if (rect.getFillColor() == sf::Color::White)
						{
							cout << endl << "Thanh tich cua ban: " << clock.restart().asMilliseconds() << "Ms" << endl;
							rect.setFillColor(sf::Color::Cyan);
							cout << "Game tiep tuc chay!!\nnhan esc de dung!\n";
						}
					}
				}
				//KEYBOARD EVENT
				if (auto key = e->getIf< sf::Event::KeyPressed>())
				{
					if (key->code == sf::Keyboard::Key::Tab)
					{
						time = dis(gen);
						gamestart = true;
						cout << "letgame started!\n";
						clock.restart();
					}

					else if (key->code == sf::Keyboard::Key::Escape)
					{
						cout << "game pause!" << endl;
						cout << "nhan space de tiep tuc!\n";
						clock.reset();
						gamestart = false;
					}
					else if (key->code == sf::Keyboard::Key::Space&& gamestart == true)
					{
						if (rect.getFillColor() == sf::Color::White)
						{
							cout << endl << "Thanh tich cua ban: " << clock.restart().asMilliseconds() << "Ms" << endl;
							rect.setFillColor(sf::Color::Cyan);
							cout << "Game tiep tuc chay!!\nnhan esc de dung!\n";
						}
					}
					else if (key->code == sf::Keyboard::Key::Space && gamestart == false)
					{
						cout << "restarting" << endl;
							gamestart = true;
							clock.restart();
					}
				}
			}
			window.clear();
			window.draw(rect);
			window.display();
	}
}

int main()
{
	osu();
}


