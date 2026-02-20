#include "Quine_McCluskey.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

Quine_McCluskey::Quine_McCluskey(int v, vector<int> m, vector<int> d):numVars(v), originalMinterms(m), dontCares(d){}

string Quine_McCluskey::toBinary(int n){
	string r = "";
	for(int i = 0; i < numVars; i++){
		r = (n % 2 == 0 ? "0" : "1") + r; // MSB truoc
		n /= 2;
	}
	return r;
}

int Quine_McCluskey::countOnesInString(string s) {
    int c = 0;
    for(char x : s) if(x == '1') c++;
    return c;
}

int Quine_McCluskey::countOne(int n){
	int count = 0;
	while(n > 0){
		if(n & 1) count++;
		n >>= 1;
	}
	return count;
}

string Quine_McCluskey::binaryToLiteral(string bin, bool isPOS){
	string out = "";
	for(int i = 0; i < bin.length(); i++){
        if(bin[i] == '-') continue;
		char var = 'A' + i;
        if(isPOS){
            if(bin[i] == '0'){
                out += var;
            }else{
                out += var;
                out += '\'';
            }
            out += " + ";
        }else{
            if(bin[i] == '1') out += var;
            else{
                out += var;
                out += '\'';
            }
        }
	}
    if(isPOS && out.length() > 3) out = out.substr(0, out.length()-3); // Xóa d?u + th?a ? cu?i c?a POS
	return (out == "") ? "1" : out; // Tra ve 1 neu triet tieu het
}

void Quine_McCluskey::searchPrimeImplicants(){
	vector<vector<Term>> currentGroups(numVars + 1);
	auto addToList = [&](const vector<int>& list){ // Day goi la Lamda function
		for(int x:list){
			string bin = toBinary(x);
			int ones = countOne(x);
			currentGroups[ones].push_back(Term(bin, {x}));
		}
	};
	
	addToList(originalMinterms);
	addToList(dontCares);
	
    //printGroup(0, currentGroups);
	int step = 1;
	while(true){
		bool foundMatch = false;
		vector<vector<Term>> nextGroups(numVars + 1);
		vector<string> addedBinaries;
		
		for(int i = 0; i < (int)nextGroups.size() - 1; i++){
			for(auto& t1:currentGroups[i]){
				for(auto& t2:currentGroups[i+1]){
					int pos = t1.checkMatch(t2);
					if(pos != -1){
						foundMatch = true;
						t1.markAsCombined();
						t2.markAsCombined();
						string newBin = t1.getBinary();
						newBin[pos] = '-';
						
						bool dup = false;
						for(const string& s:addedBinaries) if(s == newBin) dup = true;
						if(!dup){
							vector<int> newIds = t1.getMinterms();
							for(int id:t2.getMinterms()) newIds.push_back(id);
							nextGroups[countOnesInString(newBin)].push_back(Term(newBin, newIds));
							addedBinaries.push_back(newBin);
						}
					}
				}
			}			
		}
		for(auto& group : currentGroups){
			for(auto& t : group){
				if(!t.isCombined()){
					bool exists = false;
					for(const auto& pi : primeImplicants) if(pi.getBinary() == t.getBinary()) exists = true;
					if(!exists) primeImplicants.push_back(t);
				}
			}
		}
		if(!foundMatch) break;
		currentGroups = nextGroups;
        //printGroup(step++,nextGroups);
	}
}

void Quine_McCluskey::selectEssentialPrimeImplicants(){
	//Khoi tao bang danh dau (Ma tran 2 chieu: PIs x Minterms)
	//Dung vector<vector<bool>> de luu vi tri cac dau "X"
	vector<vector<bool>> chart(primeImplicants.size(), vector<bool> (originalMinterms.size(), false));
	// Dien dau X vao bang
	for(int i = 0; i < primeImplicants.size(); i++){
		for(int j = 0; j < originalMinterms.size(); j++){
			// Kiem tra xem PI thu i co chua minterm thu j khong
			for(int m:primeImplicants[i].getMinterms()){
				if(m == originalMinterms[j]){
					chart[i][j] = true; // Danh dau X
					break;	
				}
			}
		}
	}
	
	// Tim EPI
	vector<bool> mintermCovered(originalMinterms.size(), false); // mintermCovered = {F, F, F, F, F, F, F, F}. If length originalMinterms = 8
	vector<bool> piSelected(primeImplicants.size(), false); 	 // piSelected = {F, F, F}. If length primeImplicants = 3
	for(int j = 0; j < originalMinterms.size(); j++){
		int count = 0; int lastPIIndex = -1;
		for(int i = 0; i < primeImplicants.size(); i++){
			if(chart[i][j]){
				count++;
				lastPIIndex = i;
			}
		}
		
		// Neu cot j chi có 1 dau X -> PI do là Essential
		if(count == 1 && !piSelected[lastPIIndex]){
			piSelected[lastPIIndex] = true;
			finalResults.push_back(primeImplicants[lastPIIndex]);
			
			//Danh dau tat ca minterm ma PI nay bao phu la da xong
			for(int k = 0; k < originalMinterms.size(); k++)
				if(chart[lastPIIndex][k]) mintermCovered[k] = true;
		}
	}
	
	//Xu ly cac minterm còn sot lai
	while(true){
		int remainingMinterm = -1;
		for(int j = 0; j < mintermCovered.size(); j++){
			if(!mintermCovered[j]){
				remainingMinterm = j;
				break;
			}
		}
		
		if(remainingMinterm == -1) break; // Da phu het tat ca minterm
		
		// Chon PI bao phu nhieu minterm chua phu nhat
		int bestPi = -1;
		int maxCover = 0;
		for(int i = 0; i < primeImplicants.size(); i++){
			if(!piSelected[i]){
				int currentCover = 0;
				for(int k = 0; k < originalMinterms.size(); k++){
					if(chart[i][k] && !mintermCovered[k]) currentCover++;
				}
				if(currentCover > maxCover){
					maxCover = currentCover;
					bestPi = i;
				}
			}
		}
		
		if(bestPi != -1){
			piSelected[bestPi] = true;
			finalResults.push_back(primeImplicants[bestPi]);
			for(int k = 0; k < originalMinterms.size(); k++)
				if(chart[bestPi][k]) mintermCovered[k] = true;
		}else break;
	}
}

string Quine_McCluskey::displayExpression(bool isPOS){
    //cout << "\nBieu thuc rut gon: F = ";
    if(finalResults.empty()) return isPOS ? "1" : "0";
    std::string result = "";
    for(int i = 0; i < (int)finalResults.size(); i++){
        string term = binaryToLiteral(finalResults[i].getBinary(), isPOS);

        if(isPOS){
            result += "(" + term + ")";
        }else{
            result += term;
            if(i < finalResults.size()-1) result += " + ";
        }
	}
    return result;
}

void Quine_McCluskey::printGroup(int step, const vector<vector<Term>>& groups){
	cout << "\nRut gon lan " << step << ":" << endl;
	cout << left << setw(10) << "Nhom" << setw(15) << "Nhi phan" << "Cac so bao phu" << endl;
	cout << string(45, '-') << endl;
	
	for(int i = 0; i < groups.size(); i++){
		if(groups[i].empty()) continue;
		for(const auto& t:groups[i]){
			cout << left << "G" << setw(9) << i << setw(15) << t.getBinary();
			cout << "{";
			for(int m:t.getMinterms()) cout << m << " ";
			cout << "}" << (t.isCombined() ? " (V)" : "") << endl;
		}
		cout << string(45, '.') << endl;
	} 
}

void Quine_McCluskey::printPIChart() {
    cout << "\n" << string(70, '=') << endl;
    cout << "PRIME IMPLICANT CHART" << endl;
    cout << string(70, '=') << endl;
    
    cout << left << setw(15) << "PI \\ Minterm" << "|";
    for(int m : originalMinterms)cout << setw(6) << m;
	for(int d : dontCares) cout << setw(6) << to_string(d) + "d"; 
	cout << "\n" << string(15, '-') << "+" << string(originalMinterms.size() * 10.5, '-') << endl;
	
	for(const auto& pi:primeImplicants){
		cout << left << setw(15) << pi.getBinary() << "|";
		
		for(int m:originalMinterms){
			bool found = false;
			for(int pm:pi.getMinterms()){
				if(pm == m){
					found = true;
					break;
				}
			}
			if(found) cout << setw(6) << "X";
			else cout << setw(6) << " ";
		}
		for(int d:dontCares){
			bool found = false;
			for(int pm:pi.getMinterms()){
				if(pm == d){
					found = true;
					break;
				}
			}
			if(found) cout << setw(6) << "x";
			else cout << setw(6) << " ";
		}
		cout << endl;
	}
	cout << string(70, '-') << endl;
}

