#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

void pauseScreen() {
    system("pause");
}

struct player{
    string nama;
    int id;
    int gold;
    int totalBid;
    int wonAuction;
};

struct item{
    int itemID;
    string namaItem;
    string kategori;
    string rarity;
    int harga;
    bool isSold;
};

struct bid{
    string namaPenawar;
    int itemID;
    int bidID;
    int bidAmount;
};

struct AuctionListing {
    int    listingId;
    item   itemauction;
    int    startingPrice;
    int    currentHighestBid;
    string highestBidder;
    string status; 
};

int playerId=1;
int itemId=1;
int auctionListingId=1;

const int maxPlayer=8;
player players[maxPlayer];
int playerCount=0;

const int maxItem=20;
item items[maxItem];
int itemCount=0;

const int maxListingAuction=20;
AuctionListing listAuction[maxListingAuction];
int listAuctionCount=0;

void displayHeader(const string& title){
    system("cls");
    cout<<setfill('=')<<setw(50)<<"="<<endl;
    cout<<setfill(' ')<<setw(25+title.length()/2)<<title<<endl;
    cout<<setfill('=')<<setw(50)<<"="<<endl;
}

void clear(){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void savePlayersToFile(){
    ofstream file1("ah_player.txt");

    if(!file1.is_open()){
        cout<<"[!]Error: Gagal Menyimpan Data ke File"<<endl;
        return;
    }

    file1 << playerCount << "\n";
    
    // Simpan data dipisah dengan koma
    for(int i=0; i<playerCount; i++){
        file1 << players[i].id << ","
              << players[i].nama << ","
              << players[i].gold << ","
              << players[i].totalBid << ","
              << players[i].wonAuction << "\n";
    }

    file1.close();
}

void saveItemToFile(){
    ofstream file2("ah_items.txt");

    if (!file2.is_open()){
        cout<<"[!]Error: Gagal Menyimpan Data ke File"<<endl;
        return;
    }

    file2 << itemCount << "\n";
    
    for(int i=0; i<itemCount; i++){
        file2<<items[i].itemID << ","<<items[i].namaItem << ","<<items[i].rarity << ","
            <<items[i].kategori << ","<<items[i].harga << ","<<items[i].isSold << "\n";
    }

    file2.close();
}

void saveAuctionListingToFile(){
    ofstream file3("ah_listings.txt");

    if (!file3.is_open()){
        cout<<"[!]Error: Gagal Menyimpan Data ke File"<<endl;
        return;
    }

    file3 << listAuctionCount << "\n";
    
    for(int i=0; i<listAuctionCount; i++){
        file3 << listAuction[i].listingId << ","
              << listAuction[i].itemauction.itemID << ","
              << listAuction[i].itemauction.namaItem << ","
              << listAuction[i].startingPrice << ","
              << listAuction[i].currentHighestBid << ","
              << listAuction[i].highestBidder << ","
              << listAuction[i].status << "\n";
    }

    file3.close();
}

void saveAll(){
    savePlayersToFile();
    saveItemToFile();
    saveAuctionListingToFile();
}


void showmenu(){
        cout << "=========================================\n";
        cout << "         AUCTION HOUSE (PASAR LELANG)\n";
        cout << "=========================================\n";
        cout << "1. Daftarkan pemain baru\n";
        cout << "2. Daftarkan item ke lelang\n";
        cout << "3. Lihat daftar lelang aktif\n";
        cout << "4. Ajukan bid/penawaran\n";
        cout << "5. Proses antrian bid & tutup lelang\n";
        cout << "6. Cari listing lelang\n";
        cout << "7. Tampilkan listing terurut\n";
        cout << "8. Papan peringkat pemain\n";
        cout << "0. Keluar\n";  
        cout << "=========================================\n";
        cout << "Pilihan: [0-8] ";
}

void registrasiPlayer(){
    player p;
    system("cls");

    if(playerCount>=maxPlayer){
        cout<<"Player Sudah Penuh[8/8]"<<endl;
        system("pause");return;
    }

    displayHeader("Registrasi Player");

    p.id=playerId++;
    p.totalBid=0;
    p.wonAuction=0;
    bool again=true;
    cin.ignore();

    while(again){
        again=false;

        cout<<"Nama Player : "; 
        getline(cin,p.nama);

        if(p.nama.empty()||p.nama.find_first_not_of(" \t\n\r")== string::npos){
            cout<<"[!] Nama Tidak Boleh kosong"<<endl;
            again=true;
            pauseScreen();
            continue;
        }
        for(int i=0;i<playerCount;i++){
            if(players[i].nama == p.nama){
                cout<<"[!]Nama Sudah Digunakan"<<endl;
                again=true;
                pauseScreen();
                break;
            }
        }
    }

    again=true;

    while(again){
        again=false;
        cout<<"Gold Awal : "; cin>>p.gold;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');

            cout<<"[!] Input Harus Angka"<<endl;
            again=true;
        }else if(p.gold<0) {
            cout<<"Gold Awal tidak boleh mines"<<endl;
            again=true;
        }
    }

    players[playerCount]=p;
    playerCount++;

    savePlayersToFile();

    cout<<"\n[+] "<<p.nama<<" Berhasil didaftarkan"<<endl;
    cout<<"[+] Gold : "<<p.gold<<"G (Id : "<<p.id<<")"<<endl;
    pauseScreen();
}

void listItemForAuction(){
    item i;
    i.itemID= itemId++;
    i.isSold=false;
    string cats[]={"Weapon","Armour","Potion","Accessory"};
    string rar[]={"Common","Uncommon","Rare","Epic","Legendary"};
    int cat,rary;

    displayHeader("Tambahkan Item ke Lelang");
    cout<<"Nama Item : "; cin.ignore(); getline(cin,i.namaItem);
    cout<<"Kategori     : "<<endl;
    cout<<"\t1. Weapon"<<endl;
    cout<<"\t2. Armour"<<endl;
    cout<<"\t3. Potion"<<endl;
    cout<<"\t4. Accessory"<<endl; 
    
    while(true){
    cout<<"Pilih [1-4] : ";cin>>cat;
        if(cin.fail()||cat<1||cat>4||cin.peek()!='\n'){
            clear();
            cout<<"[!] Pilihan Tidak Valid"<<endl;
        }else{
            clear();
            i.kategori=cats[cat-1];
            break;
        }
    }

    cout<<"Rarity     : "<<endl;
    cout<<"\t1. Common"<<endl;
    cout<<"\t2. Uncommon"<<endl;
    cout<<"\t3. Rare"<<endl;
    cout<<"\t4. Epic"<<endl;
    cout<<"\t5. Legendary"<<endl;
    
    while(true){
    cout<<"Pilih [1-5] : ";cin>>rary;
        if(cin.fail()||rary<1||rary>5||cin.peek()!='\n'){
            clear();
            cout<<"[!] Pilihan Tidak Valid"<<endl;
        }else{
            clear();
            i.rarity=rar[rary-1];
            break;
        }
    }

    cout<<"Harga Dasar : ";cin>>i.harga;

    AuctionListing listings;
    listings.listingId = auctionListingId++;
    listings.itemauction = i;
    listings.startingPrice = i.harga;
    listings.currentHighestBid = i.harga;
    listings.highestBidder = "-";
    listings.status = "Active"; 

    items[itemCount]=i;
    itemCount++;
    listAuction[listAuctionCount]=listings;
    listAuctionCount++;

    saveAll();

    cout<<"\n[+]"<<i.namaItem<<" berhasil ditambahkan"<<endl;
    pauseScreen();
}


int main (){
    int pilihan;
    do{
        system("cls");
        showmenu();
        cin >> pilihan;

        switch (pilihan){
            case 1: 
                registrasiPlayer();
                break;
            case 2:
                listItemForAuction();
                break;
            case 3:
                // Lihat daftar lelang aktif
                break;
            case 4:
                // Ajukan bid/penawaran
                break;
            case 5:
                // Proses antrian bid & tutup lelang
                break;
            case 6:
                // Cari listing lelang
                break;
            case 7:
                // Tampilkan listing terurut
                break;
            case 8:
                // Papan peringkat pemain
                break;
            case 0:
                cout << "Keluar dari program. Bye!\n";
                break;
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi.\n";
        }
    } while (pilihan != 0);

    return 0;

}
