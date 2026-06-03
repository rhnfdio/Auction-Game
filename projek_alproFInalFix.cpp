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

const int maxPlayer=8;
player players[maxPlayer];
int playerCount=0;

const int maxItem=20;
item items[maxItem];
int itemCount=0;

const int maxListingAuction=20;
AuctionListing listAuction[maxListingAuction];
int listAuctionCount=0;

int maxBidder=20;
bid* bidders=new bid[maxBidder];
int bidCount=0;

void displayHeader(const string& title){
    cout<<right;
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

    for(int i=0; i<playerCount; i++){
        file1<< players[i].id << ","<< players[i].nama << ","<< players[i].gold << ","
            << players[i].totalBid << ","<< players[i].wonAuction << "\n";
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
        file3<< listAuction[i].listingId << ","<< listAuction[i].itemauction.itemID << ","<< listAuction[i].itemauction.namaItem << ","
            << listAuction[i].startingPrice << ","<< listAuction[i].currentHighestBid << ","<< listAuction[i].highestBidder << ","
            << listAuction[i].status << "\n";
    }

    file3.close();
}

void saveAll(){
    savePlayersToFile();
    saveItemToFile();
    saveAuctionListingToFile();
}

void loadPlayerFromFile(){
    string idF,goldF,bidF,wonF;
    ifstream file1("ah_player.txt");
    if(!file1.is_open()){
        return;
    }
    file1>>playerCount;
    file1.ignore();
    for(int i=0;i<playerCount;i++){
        getline(file1,idF,','); players[i].id=stoi(idF);
        getline(file1,players[i].nama,',');
        getline(file1,goldF,',');players[i].gold=stoi(goldF);
        getline(file1,bidF,',');players[i].totalBid=stoi(bidF);
        getline(file1,wonF,'\n');players[i].wonAuction=stoi(wonF);
    }
    file1.close();
}

void loadItemFromFile(){
    string idF,hargaF,soldF;
    ifstream file2("ah_items.txt");
    if(!file2.is_open()){
        return;
    }
    file2>>itemCount;
    file2.ignore();
    for(int i=0;i<itemCount;i++){
        getline(file2,idF,',');items[i].itemID=stoi(idF);
        getline(file2,items[i].namaItem,',');
        getline(file2,items[i].rarity,',');
        getline(file2,items[i].kategori,',');
        getline(file2,hargaF,',');items[i].harga=stoi(hargaF);
        getline(file2,soldF,'\n');items[i].isSold=stoi(soldF);
    }
    file2.close();
}

void loadAuctionListingFromFile(){
    string listingIdF,itemIdF,startPriceF,highBidF;
    ifstream file3("ah_listings.txt");
    if(!file3.is_open()){
        return;
    }
    file3>>listAuctionCount;
    file3.ignore();
    for(int i=0;i<listAuctionCount;i++){
        getline(file3,listingIdF,',');listAuction[i].listingId=stoi(listingIdF);
        getline(file3,itemIdF,',');listAuction[i].itemauction.itemID=stoi(itemIdF);
        getline(file3,listAuction[i].itemauction.namaItem,',');
        getline(file3,startPriceF,',');listAuction[i].startingPrice=stoi(startPriceF);
        getline(file3,highBidF,',');listAuction[i].currentHighestBid=stoi(highBidF);
        getline(file3,listAuction[i].highestBidder,',');
        getline(file3,listAuction[i].status,'\n');
    }
    file3.close();
}

void showmenu(){
        cout << "=========================================\n";
        cout << "             AUCTION GAME\n";
        cout << "=========================================\n";
        cout << "1. Daftarkan pemain baru\n";
        cout << "2. Daftarkan item ke lelang\n";
        cout << "3. Lihat daftar lelang aktif\n";
        cout << "4. Ajukan bid/penawaran\n";
        cout << "5. Proses antrian bid & tutup lelang\n";
        cout << "6. Cari listing lelang\n";
        cout << "7. Papan Peringkat Pemain\n";
        cout << "8. Hapus Data\n";
        cout << "9. Keluar\n";  
        cout << "=========================================\n";
}

void registrasiPlayer(){
    player p;
    system("cls");

    if(playerCount>=maxPlayer){
        cout<<"Player Sudah Penuh[8/8]"<<endl;
        system("pause");return;
    }

    displayHeader("REGISTRASI PLAYER");

    p.id=playerCount+1;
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
    i.itemID= itemCount+1;
    i.isSold=false;
    string cats[]={"Weapon","Armour","Potion","Accessory"};
    string rar[]={"Common","Uncommon","Rare","Epic","Legendary"};
    int cat,rary;

    displayHeader("ADD ITEM");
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
    listings.listingId = listAuctionCount+1;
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

void activeAuction(){
    system("cls");
    cout<<right;
    cout<<setfill('=')<<setw(32)<<"="<<" DAFTAR LELANG AKTIF "<<setw(33)<<"=\n"<<endl;
    cout<<setfill('-')<<setw(85)<<"-"<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(5)<<"ID"<<"| "<<setw(15)<<"Nama Item"
                <<"| "<<setw(11)<<"Kategori"<<"| "<<setw(11)<<"Rarity"
                <<"| "<<setw(15)<<"Current Bid"<<"| "<<setw(15)<<"Highest Bidder"<<"|"<<endl;
    cout<<setfill('-')<<setw(85)<<"-"<<endl;
    bool hasActive=false;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status=="Active"){
            hasActive=true;
            string kategoriTemp="-";
            string rarityTemp="-";

            for(int j=0;j<itemCount;j++){
                if(items[j].itemID==listAuction[i].itemauction.itemID){
                    kategoriTemp=items[j].kategori;
                    rarityTemp=items[j].rarity;
                    break;
                }
            }
            cout<<setfill(' ')<<"| "<<setw(5)<<listAuction[i].listingId<<"| "<<setw(15)<<listAuction[i].itemauction.namaItem
                <<"| "<<setw(11)<<kategoriTemp<<"| "<<setw(11)<<rarityTemp<<"| "<<setw(15)<<listAuction[i].currentHighestBid
                <<"| "<<setw(15)<<listAuction[i].highestBidder<<"|"<<endl;
        }
    }


    if(!hasActive){
        cout<<"[!] Tidak ada lelang aktif saat ini"<<endl;
    }else cout<<setfill('-')<<setw(85)<<"-"<<endl;
    pauseScreen();
}

void resizeBidArr(){
    int maxTemp=maxBidder*2;
    bid* temp=new bid[maxTemp];

    for(int i=0;i<bidCount;i++){
        temp[i]=bidders[i];
    }

    delete[] bidders;
    bidders=temp;
    maxBidder=maxTemp;
}

void queueBid(){
    if(playerCount==0||itemCount==0){
        cout<<"[!] Belum ada pemain atau item yang terdaftar"<<endl;
        pauseScreen();
        return;
    }
    if(bidCount>=maxBidder){
        resizeBidArr();
    }
    bool hasActive=false;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status=="Active"){
            hasActive=true;
            break;
        }
    }
    if(!hasActive){
        cout<<"[!] Tidak ada lelang aktif saat ini"<<endl;
        pauseScreen();
        return;
    }
    displayHeader("Ajukan Penawaran");
    cout<<setfill('-')<<setw(41)<<"-"<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(4)<<"ID"<<"| "<<setw(15)<<"Nama Item"<<"| "<<setw(15)<<"Current Bid"<<"|"<<endl;
    cout<<setfill('-')<<setw(41)<<"-"<<endl;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status=="Active"){
            cout<<setfill(' ')<<"| "<<setw(4)<<listAuction[i].itemauction.itemID<<"| "<<setw(15)<<listAuction[i].itemauction.namaItem<<"| "<<setw(15)<<listAuction[i].currentHighestBid<<"|"<<endl;
        }
    }
    cout<<setfill('-')<<setw(41)<<"-"<<endl;
    cout<<"\n";
    bool again=true,found=false;
    int n=0;
    cin.ignore();
    while(again){
        again=false;
        found=false;
        cout<<"Nama Bidder : "; getline(cin,bidders[bidCount].namaPenawar);
        if(bidders[bidCount].namaPenawar.empty()||bidders[bidCount].namaPenawar.find_first_not_of(" \t\n\r")== string::npos){
            cout<<"[!] Nama Tidak Valid"<<endl;
            again=true;
            continue;
        }
        for(int i=0;i<playerCount;i++){
            if(players[i].nama==bidders[bidCount].namaPenawar){
                again=false;
                found=true;
                n=i;
                break;
            }
        }
        if(!found){
            cout<<"[!] Nama bidder tidak terdaftar"<<endl;
            again=true;
            continue;
        }
        bool haveActiveBid=false;
        for(int k=0;k<listAuctionCount;k++){
            if(listAuction[k].status=="Active"&&listAuction[k].highestBidder==bidders[bidCount].namaPenawar){
                haveActiveBid=true;
                break;
            }
        }
        if(haveActiveBid){
            cout<<"Player sudah atau sedang menjadi penawar tertinggi"<<endl;
            again=true;
            continue;
        }
    }
    again=true,found=false;
    int n_lelang=-1;
    while(again){
        again=false;
        found=false;
        cout<<"Item ID (Ketik 0 untuk batal): "; cin>>bidders[bidCount].itemID;
        if(cin.fail()||cin.peek()!='\n'){
            clear();
            cout<<"[!] Input Harus Angka"<<endl;
            again=true;
            continue;
        }
        if(bidders[bidCount].itemID==0){
            cout<<"[!] Bid dibatalkan"<<endl;
            pauseScreen();
            return;
        }
        for(int i=0;i<listAuctionCount;i++){
            if(listAuction[i].itemauction.itemID==bidders[bidCount].itemID&&listAuction[i].status=="Active"){
                again=false;
                found=true;
                n_lelang=i;
                break;
            }
        }
        if(!found){
            cout<<"[!] Item ID tidak ditemukan atau sudah tidak aktif"<<endl;
            again=true;
            continue;
        }
        if(players[n].gold<=listAuction[n_lelang].currentHighestBid){
            cout<<"[!] Gold Anda tidak cukup untuk bid di lelang ini"<<endl;
            again=true;
            continue;
        }
        cout<<"current bid : "<<listAuction[n_lelang].currentHighestBid<<"G"<<endl;
        cout<<"Gold Anda : "<<players[n].gold<<"G"<<endl;
        while(true){
        cout<<"Bid Anda : "; cin>>bidders[bidCount].bidAmount;
        if(cin.fail()||bidders[bidCount].bidAmount<0||cin.peek()!='\n'){
                clear();
                cout<<"[!] Input Harus Angka atau harus lebih besar dari 0"<<endl;
                continue;
            }else if(bidders[bidCount].bidAmount<=listAuction[n_lelang].currentHighestBid){
                cout<<"[!] Bid harus lebih tinggi dari current bid"<<endl; 
                continue;
            }else if(bidders[bidCount].bidAmount>players[n].gold){
                cout<<"[!] Gold Anda tidak cukup untuk bid ini"<<endl;
                again=true;
                continue;
            }else break;
        }
        bidders[bidCount].bidID=bidCount+1;
        listAuction[n_lelang].currentHighestBid=bidders[bidCount].bidAmount;
        listAuction[n_lelang].highestBidder=bidders[bidCount].namaPenawar;
        bidCount++;
        saveAll();
        cout<<"\n[+] Bid berhasil ditambahkan"<<endl;
        break;
    }
    pauseScreen();
}

void processBidQueue(){
    int activeCount=0;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status=="Active"&&listAuction[i].highestBidder!="-"){
            activeCount++;
        }
    }
    if(activeCount==0){
        cout<<"[!] Tidak ada lelang aktif atau penawaran saat ini"<<endl;
        pauseScreen();
        return;
    }
    displayHeader("PROSES BID & TUTUP LELANG");
    cout<<"[+]Antrian bid saat ini : "<<activeCount<<endl;
    cout<<setfill('-')<<setw(52)<<"-"<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(15)<<"Nama Item"<<"| "<<setw(15)<<"Current Bid"<<"| "
        <<setw(15)<<"Highest Bidder"<<"|"<<endl;
    cout<<setfill('-')<<setw(52)<<"-"<<endl;
    for(int k=0;k<listAuctionCount;k++){
        if(listAuction[k].status=="Active"&&listAuction[k].highestBidder!="-"){
            cout<<setfill(' ')<<"| "<<setw(15)<<listAuction[k].itemauction.namaItem<<"| "<<setw(15)<<listAuction[k].currentHighestBid
                <<"| "<<setw(15)<<listAuction[k].highestBidder<<"|"<<endl;
        }
    }
    cout<<setfill('-')<<setw(52)<<"-"<<endl;
    char confirm;
    cout<<"Apakah Anda yakin ingin memproses antrian bid dan menutup lelang? (y/n) : "; cin>>confirm;
    if(confirm=='n'||confirm=='N'){
        cout<<"[!] Proses dibatalkan, Data tidak diubah"<<endl;
        pauseScreen();
        return;
    }else if(confirm!='y'&&confirm!='Y'){
        cout<<"[!] Input tidak valid, Proses dibatalkan"<<endl;
        pauseScreen();
        return;
    }

    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status=="Active"){
            if(listAuction[i].highestBidder!="-"){
                int n_player=-1;
                for(int j=0;j<playerCount;j++){
                    if(players[j].nama==listAuction[i].highestBidder){
                        n_player=j;
                        break;
                    }
                }
                int n_item=-1;
                for(int j=0;j<itemCount;j++){
                    if(items[j].itemID==listAuction[i].itemauction.itemID){
                        n_item=j;
                    }
                }
                if(n_player!=-1){
                    players[n_player].gold-=listAuction[i].currentHighestBid;
                    players[n_player].totalBid+=listAuction[i].currentHighestBid;
                    players[n_player].wonAuction+=1;
                    if(n_item!=-1){
                        items[n_item].isSold=true;
                    }
                    listAuction[i].status="Sold";
                }
            }
        }
    }
    cout<<"[+] Proses antrian bid dan penutupan lelang berhasil dilakukan"<<endl;
    cout<<"\n";
    bidCount=0;
    saveAll();
    pauseScreen();
}

void showLeaderboard(){
    if(playerCount==0){
        cout<<"[!]Belum ada player terdaftar"<<endl;
        pauseScreen();
        return;
    }
    displayHeader("LEADERBOARD");
    cout<<"1. Urutkan berdasarkan spend gold"<<endl;
    cout<<"2. Urutkan berdasarkan jumlah lelang dimenangkan"<<endl;
    int pilihan,pil;
    while(true){
        cout<<"Pilih [1-2] : "; cin>>pilihan;
        if(cin.fail()||pilihan<1||pilihan>2||cin.peek()!='\n'){
            clear();
            cout<<"[!] Pilihan Tidak Valid"<<endl;
        }else break;
    }
    while(true){
    cout<<"\nASC/DSC [1/2] : ";cin>>pil;
        if(cin.fail()||pil<1||pil>2||cin.peek()!='\n'){
            clear();
            cout<<"[!] Pilihan Tidak Valid"<<endl;
        }else break;
    }
    player tempPlayers[maxPlayer];
    for(int i=0;i<playerCount;i++){
        tempPlayers[i]=players[i];
    }
    for(int i=0;i<playerCount-1;i++){
        for(int j=0;j<playerCount-i-1;j++){
            bool isSwapped=false;
            if(pilihan==1&&pil==1){
                if(tempPlayers[j].totalBid>tempPlayers[j+1].totalBid){
                    isSwapped=true;
                }else if(tempPlayers[j].totalBid==tempPlayers[j+1].totalBid&&tempPlayers[j].wonAuction>tempPlayers[j+1].wonAuction){
                    isSwapped=true;
                }
            }else if(pilihan==1&&pil==2){
                if(tempPlayers[j].totalBid<tempPlayers[j+1].totalBid){
                    isSwapped=true;
                }else if(tempPlayers[j].totalBid==tempPlayers[j+1].totalBid&&tempPlayers[j].wonAuction<tempPlayers[j+1].wonAuction){
                    isSwapped=true;
                }
            }else if(pilihan==2&&pil==1){
                if(tempPlayers[j].wonAuction>tempPlayers[j+1].wonAuction){
                    isSwapped=true;
                }else if(tempPlayers[j].wonAuction==tempPlayers[j+1].wonAuction&&tempPlayers[j].totalBid>tempPlayers[j+1].totalBid){
                    isSwapped=true;
                }
            }else if(pilihan==2&&pil==2){
                if(tempPlayers[j].wonAuction<tempPlayers[j+1].wonAuction){
                    isSwapped=true;
                }else if(tempPlayers[j].wonAuction==tempPlayers[j+1].wonAuction&&tempPlayers[j].totalBid<tempPlayers[j+1].totalBid){
                    isSwapped=true;
                }
            }
            if(isSwapped){
                player temp=tempPlayers[j];
                tempPlayers[j]=tempPlayers[j+1];
                tempPlayers[j+1]=temp;
            }
        }
    }
    cout<<setfill('=')<<setw(66)<<"="<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(5)<<"ID"<<"| "<<setw(20)<<"Nama Player"<<"| "<<setw(10)<<"Gold"
        <<"| "<<setw(10)<<"Total Bid"<<"| "<<setw(10)<<"Won"<<"|"<<endl;
    cout<<setfill('=')<<setw(66)<<"="<<endl;
    for(int i=0;i<playerCount;i++){
        cout<<setfill(' ')<<"| "<<setw(5)<<tempPlayers[i].id<<"| "<<setw(20)<<tempPlayers[i].nama<<"| "
            <<setw(10)<<tempPlayers[i].gold<<"| "<<setw(10)<<tempPlayers[i].totalBid<<"| "
            <<setw(10)<<tempPlayers[i].wonAuction<<"|"<<endl;
    }
    cout<<setfill('=')<<setw(66)<<"="<<endl;
    pauseScreen();
}

void searchListing(){
    displayHeader("CARI LISTING LELANG");
    string conditionS;
    bool found=false;
    cin.ignore();
    while(true){
        cout<<"Cari berdasarkan status lelang (Active/Sold) : ";getline(cin,conditionS);
        if(conditionS!="Active"&&conditionS!="Sold"){
            cout<<"[!] Input tidak valid, masukkan 'Active' atau 'Sold'"<<endl;
        }else break;
    }
    cout<<"\n[+] Hasil pencarian listing dengan status '"<<conditionS<<"' : "<<endl;
    cout<<setfill('-')<<setw(80)<<"-"<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(3)<<"ID"<<"| "<<setw(15)<<"Nama Item"
                <<"| "<<setw(15)<<"Starting Price"<<"| "<<setw(12)<<"Highest Bid"
                <<"| "<<setw(15)<<"Highest Bidder"<<"| "<<setw(7)<<"Status"<<"|"<<endl;
    cout<<setfill('-')<<setw(80)<<"-"<<endl;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status==conditionS){
            found=true;
            cout<<setfill(' ')<<left<<"| "<<setw(3)<<listAuction[i].listingId<<"| "<<setw(15)<<listAuction[i].itemauction.namaItem
                <<"| "<<setw(15)<<listAuction[i].startingPrice<<"| "<<setw(12)<<listAuction[i].currentHighestBid
                <<"| "<<setw(15)<<listAuction[i].highestBidder<<"| "<<setw(7)<<listAuction[i].status<<"|"<<endl;
        }
    } 
    if(!found){
        cout<<"[!] Tidak ada listing dengan status '"<<conditionS<<"'"<<endl;
    }else cout<<setfill('-')<<setw(80)<<"-"<<endl;
    pauseScreen();  
}

void deletePlayer(){
    displayHeader("HAPUS PLAYER");

    if(playerCount==0){
        cout<<"[!] Belum ada player terdaftar"<<endl;
        pauseScreen();
        return;
    }

    cout<<setfill('-')<<setw(66)<<"-"<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(5)<<"ID"<<"| "<<setw(20)<<"Nama Player"<<"| "<<setw(10)<<"Gold"
        <<"| "<<setw(10)<<"Total Bid"<<"| "<<setw(10)<<"Won"<<"|"<<endl;
    cout<<setfill('-')<<setw(66)<<"-"<<endl;
    for(int i=0;i<playerCount;i++){
        cout<<setfill(' ')<<"| "<<setw(5)<<players[i].id<<"| "<<setw(20)<<players[i].nama<<"| "
            <<setw(10)<<players[i].gold<<"| "<<setw(10)<<players[i].totalBid<<"| "
            <<setw(10)<<players[i].wonAuction<<"|"<<endl;
    }
    cout<<setfill('-')<<setw(66)<<"-"<<endl;

    int delId;
    bool found=false;
    int idx=-1;
    while(true){
        cout<<"\nMasukkan ID Player yang ingin dihapus (0 untuk batal) : "; cin>>delId;
        if(cin.fail()||cin.peek()!='\n'){
            clear();
            cout<<"[!] Input Harus Angka"<<endl;
            continue;
        }
        if(delId==0){
            cout<<"[!] Penghapusan dibatalkan"<<endl;
            pauseScreen();
            return;
        }
        for(int i=0;i<playerCount;i++){
            if(players[i].id==delId){
                found=true;
                idx=i;
                break;
            }
        }
        if(!found){
            cout<<"[!] ID Player tidak ditemukan"<<endl;
            continue;
        }
        break;
    }

    bool isActiveBidder=false;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].status=="Active"&&listAuction[i].highestBidder==players[idx].nama){
            isActiveBidder=true;
            break;
        }
    }
    if(isActiveBidder){
        cout<<"[!] Player tidak dapat dihapus karena sedang menjadi penawar tertinggi di lelang aktif"<<endl;
        pauseScreen();
        return;
    }

    char confirm;
    cout<<"Yakin ingin menghapus player '"<<players[idx].nama<<"'? (y/n) : "; cin>>confirm;
    if(confirm!='y'&&confirm!='Y'){
        cout<<"[!] Penghapusan dibatalkan"<<endl;
        pauseScreen();
        return;
    }

    for(int i=idx;i<playerCount-1;i++){
        players[i]=players[i+1];
    }
    playerCount--;

    savePlayersToFile();
    cout<<"[+] Player berhasil dihapus"<<endl;
    pauseScreen();
}

void deleteItem(){
    displayHeader("HAPUS ITEM");

    if(itemCount==0){
        cout<<"[!] Belum ada item terdaftar"<<endl;
        pauseScreen();
        return;
    }

    cout<<setfill('-')<<setw(72)<<"-"<<endl;
    cout<<setfill(' ')<<left<<"| "<<setw(5)<<"ID"<<"| "<<setw(15)<<"Nama Item"
        <<"| "<<setw(11)<<"Kategori"<<"| "<<setw(11)<<"Rarity"<<"| "<<setw(10)<<"Harga"<<"| "<<setw(7)<<"Status"<<"|"<<endl;
    cout<<setfill('-')<<setw(72)<<"-"<<endl;
    for(int i=0;i<itemCount;i++){
        string statusStr = items[i].isSold ? "Sold" : "Active";
        cout<<setfill(' ')<<"| "<<setw(5)<<items[i].itemID<<"| "<<setw(15)<<items[i].namaItem
            <<"| "<<setw(11)<<items[i].kategori<<"| "<<setw(11)<<items[i].rarity
            <<"| "<<setw(10)<<items[i].harga<<"| "<<setw(7)<<statusStr<<"|"<<endl;
    }
    cout<<setfill('-')<<setw(72)<<"-"<<endl;

    int delId;
    bool found=false;
    int idx=-1;
    while(true){
        cout<<"\nMasukkan ID Item yang ingin dihapus (0 untuk batal) : "; cin>>delId;
        if(cin.fail()||cin.peek()!='\n'){
            clear();
            cout<<"[!] Input Harus Angka"<<endl;
            continue;
        }
        if(delId==0){
            cout<<"[!] Penghapusan dibatalkan"<<endl;
            pauseScreen();
            return;
        }
        for(int i=0;i<itemCount;i++){
            if(items[i].itemID==delId){
                found=true;
                idx=i;
                break;
            }
        }
        if(!found){
            cout<<"[!] ID Item tidak ditemukan"<<endl;
            continue;
        }
        break;
    }

    bool isActiveListing=false;
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].itemauction.itemID==items[idx].itemID&&listAuction[i].status=="Active"){
            isActiveListing=true;
            break;
        }
    }
    if(isActiveListing){
        cout<<"[!] Item tidak dapat dihapus karena masih dalam lelang aktif"<<endl;
        pauseScreen();
        return;
    }

    char confirm;
    cout<<"Yakin ingin menghapus item '"<<items[idx].namaItem<<"'? (y/n) : "; cin>>confirm;
    if(confirm!='y'&&confirm!='Y'){
        cout<<"[!] Penghapusan dibatalkan"<<endl;
        pauseScreen();
        return;
    }

    int newListCount=0;
    AuctionListing tempList[maxListingAuction];
    for(int i=0;i<listAuctionCount;i++){
        if(listAuction[i].itemauction.itemID!=items[idx].itemID){
            tempList[newListCount++]=listAuction[i];
        }
    }
    for(int i=0;i<newListCount;i++) listAuction[i]=tempList[i];
    listAuctionCount=newListCount;

    for(int i=idx;i<itemCount-1;i++){
        items[i]=items[i+1];
    }
    itemCount--;

    saveAll();
    cout<<"[+] Item berhasil dihapus"<<endl;
    pauseScreen();
}

void deleteMenu(){
    displayHeader("HAPUS DATA");
    cout<<"1. Hapus Player"<<endl;
    cout<<"2. Hapus Item"<<endl;
    cout<<"3. Kembali"<<endl;
    cout<<setfill('-')<<setw(50)<<"-"<<endl;

    int pilihan;
    while(true){
        cout<<"Pilih [1-3] : "; cin>>pilihan;
        if(cin.fail()||pilihan<1||pilihan>3||cin.peek()!='\n'){
            clear();
            cout<<"[!] Pilihan Tidak Valid"<<endl;
        }else break;
    }

    switch(pilihan){
        case 1: deletePlayer(); break;
        case 2: deleteItem(); break;
        case 3: break;
    }
}

int main (){
    int pilihan;
    loadPlayerFromFile();
    loadItemFromFile();
    loadAuctionListingFromFile();
    do{
        system("cls");
        showmenu();
        while(true){
            cout<<"Pilihan [1-9] : "; cin>>pilihan;
            if(cin.fail()||pilihan<1||pilihan>9||cin.peek()!='\n'){
                clear();
                cout<<"[!] Pilihan Tidak Valid"<<endl;
            }else break;
        }

        switch (pilihan){
            case 1: 
                registrasiPlayer();
                break;
            case 2:
                listItemForAuction();
                break;
            case 3:
                activeAuction();
                break;
            case 4:
                queueBid();
                break;
            case 5:
                processBidQueue();
                break;
            case 6:
                searchListing();
                break;
            case 7:
                showLeaderboard();
                break;
            case 8:
                deleteMenu();
                break;
            case 9: 
                saveAll();
                delete[] bidders;
                cout<<"Keluar dari program. Bye!\n";
                break;
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi.\n";
        }
    } while (pilihan != 9);
    return 0;
}
