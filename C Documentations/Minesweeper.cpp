int main() {
    srand(time(0));
    int gamemode, baris, kolom, jumlahD, jumlahT;

    while (true) {
        cout << "1. Easy\n2. Medium\n3. Hard\n4. Impossible\n";
        cout << "Gamemode yang dipilih: ";
        cin >> gamemode;

        if (gamemode == 1) {
            baris = 4; kolom = 4; jumlahD = 3; jumlahT = 3; break;
        } else if (gamemode == 2) {
            baris = 5; kolom = 5; jumlahD = 3; jumlahT = 3; break;
        } else if (gamemode == 3) {
            baris = 6; kolom = 6; jumlahD = 4; jumlahT = 4; break;
        } else if (gamemode == 4) {
            baris = 9; kolom = 9; jumlahD = 5; jumlahT = 5; break;
        } else {
            cout << "Pilihan tidak valid. Coba lagi.\n\n";
        }
    }