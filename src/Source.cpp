#include "RingBuffer\SpScRingBuffer.h"
#include <iostream>
#include <thread>

int main()
{
	SpScRingBuffer<int> rb(16);

	std::thread producer([&rb]()
		{
			int counter = 0;
			while (true)
			{
				if (counter > 30)
				{
					break;
				}

				if(rb.push(counter))
					counter++;
			}
		});
	producer.detach();
	std::thread consumer([&rb]()
		{
			int counter = 0;
			while (true)
			{
				if (counter > 30)
				{
					break;
				}
				else if (counter == 16)
				{
					std::cout << std::endl;
				}
				int rv = 0;
				if (rb.pop(rv))
				{
					std::cout << rv << std::endl;

					counter++;
				}

			}
		});
	consumer.join();
	
}