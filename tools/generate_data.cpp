#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

const double VOLUME_MIN = 0.0;
const double VOLUME_MAX = 1000000.0;
const double KUALITAS_MIN = 0.0;
const double KUALITAS_MAX = 100.0;
const double KONTINUITAS_MIN = 0.0;
const double KONTINUITAS_MAX = 24.0;
const double KEBUTUHAN_MIN = 0.0;
const double KEBUTUHAN_MAX = 1000000.0;
const double JARAK_MIN = 0.0;
const double JARAK_MAX = 1000.0;
const int RECORD_COUNT = 30;

struct Candidate {
    std::string kode;
    std::string wilayah;
    std::string skenario;
    double volume = 0.0;
    double kualitas = 0.0;
    double kontinuitas = 0.0;
    double kebutuhan = 0.0;
    double jarak = 0.0;
    double defisit = 0.0;
};

double clampValue(double x, double lo, double hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

double round2(double x) {
    return std::round(x * 100.0) / 100.0;
}

std::string makeKode(int index) {
    int number = index + 1;
    std::string digits = std::to_string(number);
    while (digits.size() < 3) {
        digits = "0" + digits;
    }
    return "K04-" + digits;
}

void buildDataset(int seed, std::vector<Candidate>& data) {
    std::mt19937 rng(static_cast<unsigned int>(seed));
    std::uniform_real_distribution<double> unit(0.0, 1.0);

    const std::string skenarioNames[3] = {
        "Perkotaan Fiktif",
        "Pinggiran Fiktif",
        "Perdesaan Fiktif"
    };
    const double meanLayanan[3] = {0.72, 0.52, 0.32};
    const double meanPermintaan[3] = {0.68, 0.50, 0.35};

    data.clear();
    data.reserve(RECORD_COUNT);

    for (int i = 0; i < RECORD_COUNT; ++i) {
        int skenarioIndex = i % 3;
        double areaNoiseA = (unit(rng) - 0.5);
        double areaNoiseB = (unit(rng) - 0.5);
        double noiseA = (unit(rng) + unit(rng) + unit(rng) - 1.5) * 2.0;
        double noiseB = (unit(rng) + unit(rng) + unit(rng) - 1.5) * 2.0;
        double noiseC = (unit(rng) + unit(rng) + unit(rng) - 1.5) * 2.0;
        double noiseD = (unit(rng) + unit(rng) + unit(rng) - 1.5) * 2.0;
        double noiseE = (unit(rng) + unit(rng) + unit(rng) - 1.5) * 2.0;

        double layanan = clampValue(meanLayanan[skenarioIndex] + areaNoiseA * 0.50, 0.05, 0.98);
        double permintaan = clampValue(meanPermintaan[skenarioIndex] + areaNoiseB * 0.50, 0.05, 0.98);

        double volume = clampValue(12000.0 + layanan * 160000.0 + noiseA * 9000.0,
                                   VOLUME_MIN, VOLUME_MAX);
        double kontinuitas = clampValue(1.0 + layanan * 21.0 + noiseB * 1.8,
                                        KONTINUITAS_MIN, KONTINUITAS_MAX);
        double kualitas = clampValue(25.0 + layanan * 44.0 + (kontinuitas / 24.0) * 24.0 + noiseC * 6.0,
                                     KUALITAS_MIN, KUALITAS_MAX);
        double kebutuhan = clampValue(8000.0 + permintaan * 140000.0 + noiseD * 13000.0,
                                      KEBUTUHAN_MIN, KEBUTUHAN_MAX);
        double jarak = clampValue(20.0 + (1.0 - layanan) * 540.0 + permintaan * 170.0 + noiseE * 55.0,
                                  JARAK_MIN, JARAK_MAX);

        Candidate c;
        c.kode = makeKode(i);
        c.wilayah = "Wilayah Fiktif " + makeKode(i).substr(4);
        c.skenario = skenarioNames[skenarioIndex];
        c.volume = round2(volume);
        c.kualitas = round2(kualitas);
        c.kontinuitas = round2(kontinuitas);
        c.kebutuhan = round2(kebutuhan);
        c.jarak = round2(jarak);
        data.push_back(c);
    }

    // Edge-case fixtures inside the 30 VALID records (still within valid ranges).
    data[0].volume = 0.0;                 // batas minimum volume (valid)
    data[1].kontinuitas = 24.0;           // batas maksimum kontinuitas (valid)
    data[2].kualitas = 100.0;             // batas maksimum indeks kualitas (valid)
    data[25].kebutuhan = 0.0;             // batas minimum kebutuhan (valid)
    data[26].kontinuitas = 0.0;           // batas minimum kontinuitas (valid)
    data[26].jarak = 1000.0;              // batas maksimum jarak (valid)
    data[27].kualitas = 0.0;              // batas minimum indeks kualitas (valid)

    // Twin records: identical numeric values to exercise exact score tie and kode tie-break.
    Candidate twin = data[28];
    twin.skenario = "Perkotaan Fiktif";
    twin.volume = 65000.0;
    twin.kualitas = 72.5;
    twin.kontinuitas = 18.0;
    twin.kebutuhan = 82000.0;
    twin.jarak = 0.0;                     // batas minimum jarak (valid)
    data[28] = twin;
    data[29] = twin;
    data[28].kode = makeKode(28);
    data[28].wilayah = "Wilayah Fiktif " + makeKode(28).substr(4);
    data[29].kode = makeKode(29);
    data[29].wilayah = "Wilayah Fiktif " + makeKode(29).substr(4);

    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i].defisit = round2(std::max(0.0, data[i].kebutuhan - data[i].volume));
    }
}

bool validateDataset(const std::vector<Candidate>& data, std::string& error) {
    if (data.size() != static_cast<std::size_t>(RECORD_COUNT)) {
        error = "jumlah record bukan 30";
        return false;
    }
    for (std::size_t i = 0; i < data.size(); ++i) {
        const Candidate& c = data[i];
        if (c.kode.empty() || c.wilayah.empty() || c.skenario.empty()) {
            error = "identitas record kosong";
            return false;
        }
        for (std::size_t j = i + 1; j < data.size(); ++j) {
            if (data[j].kode == c.kode) {
                error = "duplikasi kode: " + c.kode;
                return false;
            }
        }
        if (!std::isfinite(c.volume) || !std::isfinite(c.kualitas) ||
            !std::isfinite(c.kontinuitas) || !std::isfinite(c.kebutuhan) ||
            !std::isfinite(c.jarak) || !std::isfinite(c.defisit)) {
            error = "nilai non-finite pada " + c.kode;
            return false;
        }
        if (c.volume < VOLUME_MIN || c.volume > VOLUME_MAX ||
            c.kualitas < KUALITAS_MIN || c.kualitas > KUALITAS_MAX ||
            c.kontinuitas < KONTINUITAS_MIN || c.kontinuitas > KONTINUITAS_MAX ||
            c.kebutuhan < KEBUTUHAN_MIN || c.kebutuhan > KEBUTUHAN_MAX ||
            c.jarak < JARAK_MIN || c.jarak > JARAK_MAX || c.defisit < 0.0) {
            error = "nilai di luar rentang valid pada " + c.kode;
            return false;
        }
        double expectedDefisit = round2(std::max(0.0, c.kebutuhan - c.volume));
        if (std::fabs(c.defisit - expectedDefisit) > 0.001) {
            error = "defisit tidak konsisten pada " + c.kode;
            return false;
        }
    }
    return true;
}

bool writeCsv(const std::string& path, int seed, const std::vector<Candidate>& data, std::string& error) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) {
        error = "gagal membuka file output: " + path;
        return false;
    }
    out << "kode,wilayah_fiktif,skenario_fiktif,"
        << "volume_air_tersedia_liter_per_hari,indeks_kualitas_air_simulasi,"
        << "kontinuitas_pasokan_jam_per_hari,kebutuhan_air_penerima_liter_per_hari,"
        << "defisit_kebutuhan_liter_per_hari,jarak_distribusi_km,status,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < data.size(); ++i) {
        const Candidate& c = data[i];
        out << c.kode << ',' << c.wilayah << ',' << c.skenario << ','
            << c.volume << ',' << c.kualitas << ',' << c.kontinuitas << ','
            << c.kebutuhan << ',' << c.defisit << ',' << c.jarak
            << ",VALID,SYNTHETIC," << seed << '\n';
    }
    if (!out.good()) {
        error = "gagal menulis file output: " + path;
        return false;
    }
    return true;
}

} // namespace

int main(int argc, char** argv) {
    int seed = 42;
    if (argc > 1) {
        try {
            seed = std::stoi(argv[1]);
        } catch (...) {
            std::cerr << "Seed tidak valid. Gunakan angka bulat, contoh: ./generate_data 42\n";
            return 1;
        }
    }

    std::vector<Candidate> data;
    buildDataset(seed, data);

    std::string error;
    if (!validateDataset(data, error)) {
        std::cerr << "Validasi gagal: " << error << '\n';
        return 1;
    }

    const std::string outputPath = "data/dataset_synthetic.csv";
    if (!writeCsv(outputPath, seed, data, error)) {
        std::cerr << "Validasi/penulisan gagal: " << error << '\n';
        return 1;
    }

    std::cout << "Generated synthetic dataset: " << data.size() << " records\n";
    std::cout << "seed=" << seed << '\n';
    std::cout << "data_origin=SYNTHETIC\n";
    std::cout << "status=VALID count=" << data.size() << '\n';
    std::cout << "output=" << outputPath << '\n';
    std::cout << "validation=PASS\n";
    return 0;
}
