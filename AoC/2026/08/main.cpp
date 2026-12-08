#include <bits/stdc++.h>
using namespace std;

template <typename T>
T read_field(istream& input) {
    string line;
    getline(input, line);

    istringstream field(line);
    field.exceptions(ios::failbit);
    field.ignore(numeric_limits<streamsize>::max(), ':');

    T value{};
    field >> value;
    return value;
}

__uint128_t triangular(uint64_t step) {
    const __uint128_t n = step;
    return n * (n + 1) / 2;
}

char letter_at(const string& seed, uint64_t position) {
    while (position >= seed.size()) {
        const uint64_t index = position - seed.size();
        uint64_t low = 1, high = index + 1;
        while (low < high) {
            const uint64_t mid = midpoint(low, high);
            if (triangular(mid) <= index)
                low = mid + 1;
            else
                high = mid;
        }

        const uint64_t offset = index - static_cast<uint64_t>(triangular(low - 1));
        position = 2 * (low - 1) - offset;
    }
    return seed[position];
}

string get_password(const string& seed, uint64_t start, size_t length) {
    string password;
    password.reserve(length);
    for (size_t i = 0; i < length; ++i)
        password += letter_at(seed, start + i);
    return password;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    const string seed = read_field<string>(cin);
    const uint64_t start = read_field<uint64_t>(cin) - 1;
    const size_t length = read_field<size_t>(cin);

    constexpr uint64_t start_offset = 100000000000000;
    cout << get_password(seed, start, length) << '\n';
    cout << get_password(seed, start + start_offset, length) << '\n';

    return 0;
}
