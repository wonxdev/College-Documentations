#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

void tampilMap(const vector<vector<char>>& map){
    for (int i = 0; i < map.size(); i++){
        for (int j = 0; j < map[i].size(); j++){
            cout<<map[i][j]<<" ";
        }
        cout<<endl;
    }
}

vector<vector<char>> createTaman(int row, int column, int D, int T){
    vector<vector<char>> taman(row, vector<char>(column, 'C'));
    while (D>0){
        int r = rand()%row;
        int c = rand()%column;
        if (taman[r][c] == 'C'){
            taman[r][c] = 'D';
            D--;
        }
    }
    while (T>0){
        int r = rand()%row;
        int c = rand()%column;
        if (taman[r][c] == 'C'){
            taman[r][c] = 'T';
            T--;
        }
    }
    return taman;
}

void mengecek(
    const vector<vector<char>>& taman,
    const vector<vector<char>>& tebakan,
    int& lives,
    int r,
    int c
){
    int b = taman.size();
    int k = taman[0].size();
    if (lives<=0) return;
    lives--;
    cout<<"Pengecekan dilakukan, nyawa berkurang 1.\n";
    vector<vector<char>> preview = tebakan;
    int dr[9] = {-1,-1,-1, 0,0,0, 1,1,1};
    int dc[9] = {-1, 0, 1,-1,0,1,-1,0,1};
    for (int i = 0; i < 9; i++){
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (nr >= 0 && nr < b && nc >= 0 && nc < k){
            if (preview[nr][nc] == '?'){
                preview[nr][nc] = taman[nr][nc];
            }
        }
    }
    cout<<"\nHasil penciuman anjing (sementara):\n";
    tampilMap(preview);
}

void gameLoop(
    vector<vector<char>>& taman,
    vector<vector<char>>& tebakan,
    int& lives,
    int& dFound,
    int jumlahD
){
    int baris = taman.size();
    int kolom = taman[0].size();
    while (lives>0 && dFound<jumlahD){
        cout<<"\nArea halaman:\n";
        tampilMap(tebakan);
        cout<<"\nNyawa: "<<lives<<endl;
        cout<<"Pilih aksi (1 = gali, 2 = mengendus): ";
        int aksi;
        cin>>aksi;
        if(aksi !=1 && aksi !=2){
            cout<<"Aksi tidak valid. Pilih 1 atau 2.\n";
            continue;
        }
        int r, c;
        cout<<"Masukkan baris dan kolom (beri spasi): ";
        cin>>r>>c;
        if (r<0 || r>=baris || c<0 || c>=kolom){
            cout<<"Koordinat di luar halaman.\n";
            continue;
        }
        if (aksi == 2){
            mengecek(taman, tebakan, lives, r, c);
            continue;
        }
        if (tebakan[r][c] != '?'){
            cout<<"Tanah sudah digali.\n";
            continue;
        }
        tebakan[r][c] = taman[r][c];
        if (taman[r][c] == 'D'){
            dFound++;
            cout<<"Anjing menemukan satu Daging!\n";
        } else if (taman[r][c] == 'T'){
            lives++;
            cout<<"Anjing menemukan satu Tulang! Nyawa bertambah.\n";
        } else{
            lives--;
            cout<<"Waduh, anjing memakan Coklat! Nyawa berkurang.\n";
        }
    }
}

int main() {
    srand(time(0));

    int gamemode;
    int baris;
    int kolom;
    int jumlahD;
    int jumlahT;

    while (true) {
        cout << "1. Easy\n2. Medium\n3. Hard\n4. Impossible\nGamemode yang dipilih: ";
        cin >> gamemode;

        if (gamemode == 1) {
            baris = 4;
            kolom = 4;
            jumlahD = 3;
            jumlahT = 3;
            break;
        } else if (gamemode == 2) {
            baris = 5;
            kolom = 5;
            jumlahD = 3;
            jumlahT = 3;
            break;
        } else if (gamemode == 3) {
            baris = 6;
            kolom = 6;
            jumlahD = 4;
            jumlahT = 4;
            break;
        } else if (gamemode == 4) {
            baris = 9;
            kolom = 9;
            jumlahD = 5;
            jumlahT = 5;
            break;
        } else {
            cout << "Pilihan tidak tersedia. Coba lagi.\n\n";
        }
    }

    int lives = 3;
    int dFound = 0;

    vector<vector<char>> taman = createTaman(baris, kolom, jumlahD, jumlahT);
    vector<vector<char>> tebakan(baris, vector<char>(kolom, '?'));

    gameLoop(taman, tebakan, lives, dFound, jumlahD);

    if (dFound == jumlahD) {
        cout << "\nAnjing berhasil mengumpulkan semua Daging di halaman! Kamu menang!\n";
    } else {
        cout << "\nWaduh, anjing keracunan Coklat dna kehabisan nyawa! Kamu kalah..\n";
    }

    cout << "\nIsi asli setiap petak halaman:\n";
    tampilMap(taman);

    return 0;
}