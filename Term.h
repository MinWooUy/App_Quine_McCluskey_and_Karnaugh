#ifndef TERM_H
#define TERM_H

#include <vector>
#include <string>

class Term{
private:
	std::string binary;
	std::vector<int> minterms;
	bool combined;
public:
	Term(std::string b, std::vector<int> m) : binary(b), minterms(m), combined(false){}
	std::string getBinary() const{return binary;}
	std::vector<int> getMinterms() const{return minterms;}
	bool isCombined() const{return combined;}
	void markAsCombined() { combined = true; }
    int checkMatch(const Term& other) const {
        if (binary.length() != other.binary.length()) return -1;
        int diffCount = 0, pos = -1;
        for (int i = 0; i < binary.length(); i++)
            if (binary[i] != other.binary[i]) { diffCount++; pos = i; }
        return diffCount == 1 ? pos : -1;
    }
};

#endif
