#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <random>
#include <string>

#include "movie.h"
#include "dynamic_array.h"
#include "bst.h"
#include "hash_map.h"
#include "data_generator.h"

using namespace std;
using namespace std::chrono;

void logCSV(ofstream& csv, int n, const string& ds, const string& op, double ms) {
    if (csv.is_open()) {
        csv << n << "," << ds << "," << op << "," << fixed << setprecision(4) << ms << "\n";
    }
}

void runAutomatedBenchmarks() {
    int scales[] = {10000, 25000, 50000, 100000};
    int numScales = 4;

    ofstream csv("benchmarks/benchmark_results.csv");
    if (!csv.is_open()) {
        csv.open("benchmark_results.csv");
    }
    csv << "Dataset_Size,Structure_Type,Operation,Execution_Time_ms\n";

    cout << "\n========================================================================\n";
    cout << "   CINESCOPE SCALING BENCHMARKS & 10,000-OP MIXED STRESS WORKLOAD\n";
    cout << "========================================================================\n";

    mt19937 rng(12345);

    for (int s = 0; s < numScales; s++) {
        int N = scales[s];
        cout << "\n>>> Running Scale N = " << N << " records <<<\n";

        Movie* dataset = generateMovies(N, 42 + s);
        DynamicArray ds1(N);
        MovieBST ds2;
        MovieHashMap ds3(100003);

        // 1. BULK INSERTION
        auto t1 = high_resolution_clock::now();
        for (int i = 0; i < N; i++) ds1.insertMovie(dataset[i]);
        auto t2 = high_resolution_clock::now();
        double ins1 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < N; i++) ds2.insertMovie(dataset[i]);
        t2 = high_resolution_clock::now();
        double ins2 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < N; i++) ds3.insertMovie(dataset[i]);
        t2 = high_resolution_clock::now();
        double ins3 = duration<double, milli>(t2 - t1).count();

        logCSV(csv, N, "DS1_DynamicArray", "Bulk_Insert", ins1);
        logCSV(csv, N, "DS2_BST", "Bulk_Insert", ins2);
        logCSV(csv, N, "DS3_HashMap", "Bulk_Insert", ins3);

        // 2. 10,000 ID LOOKUPS
        const int NUM_LOOKUPS = 10000;
        int* lookupKeys = new int[NUM_LOOKUPS];
        uniform_int_distribution<int> idDist(100000, 100000 + N + 5000);
        for (int i = 0; i < NUM_LOOKUPS; i++) lookupKeys[i] = idDist(rng);

        volatile int sink = 0;
        t1 = high_resolution_clock::now();
        for (int i = 0; i < NUM_LOOKUPS; i++) {
            Movie* m = ds1.searchByID(lookupKeys[i]);
            if (m) sink++;
        }
        t2 = high_resolution_clock::now();
        double sea1 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < NUM_LOOKUPS; i++) {
            Movie* m = ds2.searchByID(lookupKeys[i]);
            if (m) sink++;
        }
        t2 = high_resolution_clock::now();
        double sea2 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < NUM_LOOKUPS; i++) {
            Movie* m = ds3.searchByID(lookupKeys[i]);
            if (m) sink++;
        }
        t2 = high_resolution_clock::now();
        double sea3 = duration<double, milli>(t2 - t1).count();

        logCSV(csv, N, "DS1_DynamicArray", "10k_Search_By_ID", sea1);
        logCSV(csv, N, "DS2_BST", "10k_Search_By_ID", sea2);
        logCSV(csv, N, "DS3_HashMap", "10k_Search_By_ID", sea3);
        // 3. GENRE FILTER BENCHMARK (50 queries)
        const int NUM_FILTERS = 50;
        t1 = high_resolution_clock::now();
        for (int i = 0; i < NUM_FILTERS; i++) {
            sink += ds1.filterByGenre(GENRES[i % NUM_GENRES], nullptr, 0);
        }
        t2 = high_resolution_clock::now();
        double fil1 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < NUM_FILTERS; i++) {
            sink += ds2.filterByGenre(GENRES[i % NUM_GENRES], nullptr, 0);
        }
        t2 = high_resolution_clock::now();
        double fil2 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < NUM_FILTERS; i++) {
            sink += ds3.filterByGenre(GENRES[i % NUM_GENRES], nullptr, 0);
        }
        t2 = high_resolution_clock::now();
        double fil3 = duration<double, milli>(t2 - t1).count();

        logCSV(csv, N, "DS1_DynamicArray", "50x_Genre_Filter", fil1);
        logCSV(csv, N, "DS2_BST", "50x_Genre_Filter", fil2);
        logCSV(csv, N, "DS3_HashMap", "50x_Genre_Filter", fil3);

        // 4. 10,000-OPERATION MIXED STRESS WORKLOAD
        const int STRESS_OPS = 10000;
        int nextNewID = 500000 + N;

        t1 = high_resolution_clock::now();
        for (int i = 0; i < STRESS_OPS; i++) {
            int r = i % 20;
            if (r < 14) {
                Movie* m = ds1.searchByID(lookupKeys[i]);
                if (m) sink++;
            } else if (r < 19) {
                ds1.insertMovie(Movie(nextNewID + i, "Stress_Movie", GENRES[i % NUM_GENRES], 2025));
            } else {
                sink += ds1.filterByGenre(GENRES[i % NUM_GENRES], nullptr, 0);
            }
        }
        t2 = high_resolution_clock::now();
        double str1 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < STRESS_OPS; i++) {
            int r = i % 20;
            if (r < 14) {
                Movie* m = ds2.searchByID(lookupKeys[i]);
                if (m) sink++;
            } else if (r < 19) {
                ds2.insertMovie(Movie(nextNewID + i, "Stress_Movie", GENRES[i % NUM_GENRES], 2025));
            } else {
                sink += ds2.filterByGenre(GENRES[i % NUM_GENRES], nullptr, 0);
            }
        }
        t2 = high_resolution_clock::now();
        double str2 = duration<double, milli>(t2 - t1).count();

        t1 = high_resolution_clock::now();
        for (int i = 0; i < STRESS_OPS; i++) {
            int r = i % 20;
            if (r < 14) {
                Movie* m = ds3.searchByID(lookupKeys[i]);
                if (m) sink++;
            } else if (r < 19) {
                ds3.insertMovie(Movie(nextNewID + i, "Stress_Movie", GENRES[i % NUM_GENRES], 2025));
            } else {
                sink += ds3.filterByGenre(GENRES[i % NUM_GENRES], nullptr, 0);
            }
        }
        t2 = high_resolution_clock::now();
        double str3 = duration<double, milli>(t2 - t1).count();

        logCSV(csv, N, "DS1_DynamicArray", "10k_Mixed_Stress", str1);
        logCSV(csv, N, "DS2_BST", "10k_Mixed_Stress", str2);
        logCSV(csv, N, "DS3_HashMap", "10k_Mixed_Stress", str3);

        cout << left << setw(22) << "Operation" << setw(16) << "DS1 (Array)" << setw(16) << "DS2 (BST)" << setw(16) << "DS3 (HashMap)" << "\n";
        cout << "------------------------------------------------------------------------\n";
        cout << left << setw(22) << "Bulk Insert (ms)" << setw(16) << ins1 << setw(16) << ins2 << setw(16) << ins3 << "\n";
        cout << left << setw(22) << "10k Lookups (ms)" << setw(16) << sea1 << setw(16) << sea2 << setw(16) << sea3 << "\n";
        cout << left << setw(22) << "50x Genre Filter (ms)" << setw(16) << fil1 << setw(16) << fil2 << setw(16) << fil3 << "\n";
        cout << left << setw(22) << "10k Mixed Stress (ms)" << setw(16) << str1 << setw(16) << str2 << setw(16) << str3 << "\n";

        delete[] lookupKeys;
        delete[] dataset;
    }

    csv.close();
    cout << "\n[SUCCESS] Benchmark results exported to CSV!\n";
}

int main() {
    const int DEMO_SIZE = 25000;
    Movie* demoData = generateMovies(DEMO_SIZE, 99);
    DynamicArray arr(DEMO_SIZE);
    MovieBST bst;
    MovieHashMap hmap(50021);

    for (int i = 0; i < DEMO_SIZE; i++) {
        arr.insertMovie(demoData[i]);
        bst.insertMovie(demoData[i]);
        hmap.insertMovie(demoData[i]);
    }
    delete[] demoData;

    int choice = 0;
    while (true) {
        cout << "\n================ CINESCOPE ENGINE (Active Records: " << hmap.size() << ") ================\n";
        cout << "1. Run Full Scaling Benchmarks (N = 10k, 25k, 50k, 100k) & Export CSV\n";
        cout << "2. Insert a New Movie Record (All 3 Structures)\n";
        cout << "3. Search Movie by ID (Compare DS1 vs DS2 vs DS3 Latency)\n";
        cout << "4. Filter Movies by Genre (Preview Top 10 Matches)\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runAutomatedBenchmarks();
        } else if (choice == 2) {
            int id, year;
            string title, genre;
            cout << "Enter Movie_ID (e.g., 999999): ";
            cin >> id;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Genre (Action/Sci-Fi/Drama/Comedy/Horror/Thriller): ";
            getline(cin, genre);
            cout << "Enter Release Year: ";
            cin >> year;

            Movie m(id, title, genre, year);
            arr.insertMovie(m);
            bst.insertMovie(m);
            hmap.insertMovie(m);
            cout << "[OK] Inserted '" << title << "' into DynamicArray, BST, and HashMap.\n";
        } else if (choice == 3) {
            int id;
            cout << "Enter Movie_ID to search (e.g., 100500): ";
            cin >> id;

            auto t1 = high_resolution_clock::now();
            Movie* r1 = arr.searchByID(id);
            auto t2 = high_resolution_clock::now();
            double d1 = duration<double, micro>(t2 - t1).count();

            t1 = high_resolution_clock::now();
            Movie* r2 = bst.searchByID(id);
            t2 = high_resolution_clock::now();
            double d2 = duration<double, micro>(t2 - t1).count();

            t1 = high_resolution_clock::now();
            Movie* r3 = hmap.searchByID(id);
            t2 = high_resolution_clock::now();
            double d3 = duration<double, micro>(t2 - t1).count();

            if (r3 != nullptr) {
                cout << "\n[FOUND] ID: " << r3->Movie_ID << " | Title: " << r3->Title
                     << " | Genre: " << r3->Genre << " | Year: " << r3->Release_Year << "\n";
                cout << "Lookup Time -> DS1 Array: " << d1 << " us | DS2 BST: " << d2
                     << " us | DS3 HashMap: " << d3 << " us\n";
            } else {
                cout << "[NOT FOUND] No movie with ID " << id << ".\n";
            }
        } else if (choice == 4) {
            string genre;
            cout << "Enter Genre (Action/Sci-Fi/Drama/Comedy/Horror/Thriller): ";
            cin >> genre;

            Movie* preview = new Movie[10];
            int total = hmap.filterByGenre(genre, preview, 10);
            cout << "\nTotal '" << genre << "' movies found: " << total << ". Showing first 10:\n";
            for (int i = 0; i < total && i < 10; i++) {
                cout << " - [" << preview[i].Movie_ID << "] " << preview[i].Title
                     << " (" << preview[i].Release_Year << ")\n";
            }
            delete[] preview;
        } else if (choice == 5) {
            break;
        }
    }
    return 0;
}
