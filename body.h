#pragma once
class body
{
public:
		int x = 0, y = 0;
		body& operator=(const body& other) {
			this->x = other.x;
			this->y = other.y;
			return *this;
		}
		bool operator==(const body& other) const{
			return ((this->x == other.x) && (this->y == other.y));
		}
};

