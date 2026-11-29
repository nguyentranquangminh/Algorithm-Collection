struct Bignum {
        static const int BASE = (int)1e9;
        static const int MAX_DIGIT = 5;
        int digits[MAX_DIGIT], numDigit;

        Bignum(ll x = 0) {
            numDigit = 0;
            memset(digits, 0, sizeof digits);
            if (x == 0) numDigit = 1;
            while (x > 0) {
                digits[numDigit++] = x % BASE;
                x /= BASE;
            }
        }
        Bignum(string st) {
            numDigit = 0;
            memset(digits, 0, sizeof digits);
            for (int i = st.length() - 1; i >= 0; ) {
                int j = max(0, i - 8);
                int x = 0;
                FOR(k, j, i) x = x * 10 + st[k] - '0';
                digits[numDigit++] = x;
                i = j - 1;
            }
        }

        Bignum& operator += (const Bignum& x) {
            maximize(numDigit, x.numDigit);
            int carry = 0;
            REP(i, numDigit) {
                digits[i] += x.digits[i] + carry;
                if (digits[i] >= BASE) {
                    digits[i] -= BASE;
                    carry = 1;
                } else carry = 0;
            }
            if (carry > 0) digits[numDigit++] = carry;
            return *this;
        }

        Bignum operator + (const Bignum& x) {
            Bignum res = *this;
            return res += x;
        }

        Bignum& operator -= (const Bignum& x) {
            maximize(numDigit, x.numDigit);
            int carry = 0;
            REP(i, numDigit) {
                digits[i] -= x.digits[i] + carry;
                if (digits[i] < 0) {
                    digits[i] += BASE;
                    carry = 1;
                } else carry = 0;
            }
            while (numDigit > 1 && digits[numDigit - 1] == 0) numDigit--;
            return *this;
        }

        Bignum operator - (const Bignum& x) {
            Bignum res = *this;
            return res -= x;
        }

        Bignum operator * (const Bignum& x) const {
            if (*this == 0 || x == 0) return Bignum(0);

            Bignum res;
            REP(i, numDigit) REP(j, x.numDigit) {
                ll tmp = 1LL * digits[i] * x.digits[j];
                int pos = i + j;
                while (tmp > 0) {
                    tmp += res.digits[pos];
                    res.digits[pos] = tmp % BASE;
                    tmp /= BASE;
                    pos++;
                }
            }
            res.numDigit = numDigit + x.numDigit - 1;
            if (res.digits[res.numDigit] > 0) res.numDigit++;
            return res;
        }

        #define COMPARE(x, y) (((x) > (y)) - ((x) < (y)))

        int compare(const Bignum& x) const {
            if (numDigit != x.numDigit) return COMPARE(numDigit, x.numDigit);
            FORD(i, numDigit - 1, 0) if (digits[i] != x.digits[i])
                return COMPARE(digits[i], x.digits[i]);
            return 0;
        }

        #define DEFINE_OPERATOR(o) bool operator o (const Bignum& x) const {return (compare(x) o 0);}
        DEFINE_OPERATOR(>) DEFINE_OPERATOR(>=) DEFINE_OPERATOR(==)
        DEFINE_OPERATOR(<) DEFINE_OPERATOR(<=) DEFINE_OPERATOR(!=)
        #undef DEFINE_OPERATOR

        string toString() const {
            string res;
            REP(i, numDigit) {
                int x = digits[i];
                REP(love, 9) {
                    res.push_back('0' + x % 10);
                    x /= 10;
                }
            }
            while (res.size() > 1 && res.back() == '0') res.pop_back();
            reverse(ALL(res));
            return res;
        }
};