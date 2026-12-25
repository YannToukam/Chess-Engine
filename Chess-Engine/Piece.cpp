

class Piece {
public :
		Piece() = default;
		Piece(const char& type, const char& color) : type(type), color(color) {}
		char getType() const { return type; }
		char getColor() const { return color; }
};