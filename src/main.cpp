#include <iostream>
#include <string>
#include <fstream>

using namespace std;

char* dosyaOku(const string& dosyaAdi, int& boyut) {
	ifstream dosya(dosyaAdi, ios::binary | ios::ate);

	if (!dosya.is_open())
	{
		cout << "Dosya acilamadi -> " << dosyaAdi << endl;
		return nullptr;
	}

	boyut = dosya.tellg(); // Boyutu ogrenmek ýcýn dosya sonuna gidiyoruz
	dosya.seekg(0, ios::beg);

	char* buffer = new char[boyut]; // bellekte boyut kadar yer ayýrýyoruz
	dosya.read(buffer, boyut); // dosyayý bytleri buffere kopyalýyoruz
	dosya.close();

	return buffer;
}

void xorUygula(char* buffer, int boyut, char anahtar)
{
	for (int i = 0; i < boyut; ++i)
	{
		buffer[i] ^= anahtar;
	}
}

void dosyaYaz(const string& yol, char* buffer, int boyut) {
	ofstream dosya(yol, ios::binary);
	dosya.write(buffer, boyut);
	dosya.close();

}
int main() {
	string giris, cikis;
	char anahtar;

	system("cls"); 
	cout << "        Dosyalar        " << endl;
	cout << "-------------------------" << endl;
	system("dir /b");
	cout << "-------------------------" << endl;

	cout << "Giris dosyasi: ";
	cin >> giris;

	cout << "Cikis dosyasi: ";
	cin >> cikis;

	cout << "Anahtar karakter: ";
	cin >> anahtar;

	int boyut = 0;
	char* buffer = dosyaOku(giris, boyut);

	if (buffer == nullptr) return 1;

	xorUygula(buffer, boyut, anahtar);
	dosyaYaz(cikis, buffer, boyut);

	delete[] buffer;

	cout << "Islem tamamlandi. Cikis dosyasi: " << cikis << endl;

	return 0;
}	