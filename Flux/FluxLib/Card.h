#pragma once
#include <iosfwd>

enum class Flux_suit { MERCURY, VENUS, MARS, JUPITER, SATURN };
enum class suits_size  {size=5};
enum class Flux_value {A, B, C, D, E};
enum class values_size {size=5};
enum class Flux_charge { NEGATIVE, POSITIVE};
enum class charge_size {size=2};



class Card
{
public:
	friend std::ostream& operator<<(std::ostream& os, const Card& aCard); //print(cout) card obj.
	/**
	 * 
	 * @param suitIn 
	 * @param valueIn 
	 * @param chargeIn 
	 * @param ifu 
	 */
	Card(
		Flux_suit suitIn,
		Flux_value valueIn,
		Flux_charge chargeIn,
		bool ifu = false
		):suit_(suitIn), charge_(chargeIn), val_(valueIn), is_face_up_(ifu){}

	Flux_suit getSuit() const { return suit_; } // const keyword indicates that the member func is an accessor.

	Flux_value getValue() const { return val_; }

	Flux_charge getCharge() const { return charge_; }

	bool getIsFaceUp() const { return is_face_up_; }

	void setValue(Flux_value v) { val_ = v; }


	void flip() { is_face_up_ = !(is_face_up_); }
private:
	Flux_suit suit_;
	Flux_charge charge_;
	Flux_value val_;
	bool is_face_up_;
};



