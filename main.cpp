#include <iostream>
#include <ctime>
#include <iomanip>
#include <string>
#include <cctype>
#include <vector>
#include <fstream>

using namespace std;

struct stInfo{
string accountnumber;
string pincode;
string name;
string phonnumber;
double accountBalance;
bool Flag=false;
};

vector<string> SplitString(string S1, string Delim){

vector<string> vString;
short pos = 0;
string sWord;

while ((pos = S1.find(Delim)) != std::string::npos)
{
sWord = S1.substr(0, pos);
if (sWord != "")
{
vString.push_back(sWord);
}
S1.erase(0, pos + Delim.length());
}
if (S1 != "")
{
vString.push_back(S1);
}
return vString;
}

stInfo readline(string Sdata){
stInfo info;
vector<string>Vdata=SplitString(Sdata,"#//#");
if(Vdata.size()!=0){
info.accountnumber=Vdata[0];
info.pincode=Vdata[1];
info.name=Vdata[2];
info.phonnumber=Vdata[3];
info.accountBalance=stod(Vdata[4]);
}
return info;
}

vector<stInfo> lodeFiledata(string fillname){

vector<stInfo>Vinfo;

ifstream jafr;
jafr.open(fillname,ios::in);

if(jafr.is_open()){

string Sdata;
stInfo info;

while(getline(jafr,Sdata)){
if(Sdata!=" "){
info = readline(Sdata);

 Vinfo.push_back(info);
}
}
jafr.close();

return Vinfo; }}

void PrintClientCard(stInfo Client){

cout << "\nThe following are the client details:\n";
cout << "\nAccout Number: " << Client.accountnumber;
cout << "\nPin Code : " << Client.pincode;
cout << "\nName : " << Client.name;
cout << "\nPhone : " << Client.phonnumber;
cout << "\nAccount Balance: " << Client.accountBalance;
}

bool accountisfind(string accountnumber,stInfo &info){

vector<stInfo>Vinfo = lodeFiledata("jafr.txt");

for (stInfo C:Vinfo){
    if(C.accountnumber==accountnumber){

         info = C;
        return true;
    }

}        return false;
}

string Readaccountnumber(){
string accountNumber="";
cout << "Pleas Enter Account Number: ";
cin >> accountNumber;
return accountNumber;
}

stInfo Changdata(string AccountNumber){
stInfo info;
cin.ignore();

info.accountnumber=AccountNumber;
cout << "\naccount Pincode: ";
getline(cin,info.pincode);

cout << "\nName: ";
getline(cin,info.name);

cout << "\nphone Number: ";
getline(cin,info.phonnumber);

cout << "\naccount Balance: ";
cin >> info.accountBalance;

return info;
}

stInfo MarkforUPdate(string accountnumber,vector<stInfo>&Vinfo){

 for(stInfo &C: Vinfo) {
    if(C.accountnumber==accountnumber){

       C=Changdata(accountnumber);

  return C;
  }

 }
}

string ConvertRecordToLine(stInfo Client, string Seperator ="#//#"){

string stClientRecord = "";
stClientRecord += Client.accountnumber+Seperator;
stClientRecord += Client.pincode + Seperator;
stClientRecord += Client.name + Seperator;
stClientRecord += Client.phonnumber + Seperator;
stClientRecord += to_string(Client.accountBalance);
return stClientRecord;
}

vector<stInfo>Savethenewinfo(string filname,vector<stInfo>&Vinfo){
fstream jafr;
jafr.open(filname,ios::out);
string dataline;
if(jafr.is_open()){

 for(stInfo &C:Vinfo){
  {

    dataline=ConvertRecordToLine(C);
    jafr << dataline << endl;
   }

 }
}jafr.close();
return Vinfo;
}

bool UpdateClient(string AccountNumber,vector<stInfo>&Vinfo){
stInfo info;
char Answr;


if(accountisfind(AccountNumber,info)){

    PrintClientCard(info);

cout << "\n\n\nDo you Want to Update = this Client?[Y/N];";
cin >> Answr;
 if(toupper(Answr)=='Y'){

  MarkforUPdate(AccountNumber,Vinfo);
  Savethenewinfo("jafr.txt",Vinfo);

  cout << "\n\n Client UPdated successfully.\n\n";

return true;
 }

}
else
 {cout << "\n\n\nAccount Number [" << AccountNumber <<"] Not Found!\n\n\n";

 return false;}
 }

int main(){

vector<stInfo>Vinfo=lodeFiledata("jafr.txt");
string AccountNumber=Readaccountnumber();

UpdateClient(AccountNumber,Vinfo);
}
