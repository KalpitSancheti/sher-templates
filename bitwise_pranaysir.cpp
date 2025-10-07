auto rangeAND = [&](int L, int R) {

    if (L == R)
        return L;
    
    int ans = 0;

    for (int bit = 63; bit >= 0; --bit) {

        if ((L & (1LL << bit)) != (R & (1LL << bit)))
            break;
        
        else
            ans |= (L & (1LL << bit));
    }

    return ans;
};

auto findMSB = [&](int x) {
    
    if (x == 0)
        return 0LL;

    return 63LL - __builtin_clzll(x);
}; 

auto findMSB_1Based = [&](int x) {

    if (x == 0)
        return 0LL;

    return 64LL - __builtin_clzll(x);
};

auto rangeOR = [&](int L, int R) {

    if (L == R)
        return L;

    int x1 = L, x2 = R;
    int msbL = findMSB(x1), msbR = findMSB(x2);

    int ans = 0;

    while (msbL == msbR) {

        ans |= (1LL << msbL);

        x1 -= (1LL << msbL);
        x2 -= (1LL << msbL);

        msbL = findMSB(x1), msbR = findMSB(x2);
    }

    int maxMSB = max(msbL, msbR);

    for (int i = maxMSB; i >= 0; i--) 
        ans |= (1LL << i);
    
    return ans;
};

auto xorFrom1 = [&](int N) {

    int mod4 = N % 4;

    if (mod4 == 0)  
        return N;
    
    else if (mod4 == 1)
        return 1LL;
    
    else if (mod4 == 2)
        return N + 1;
    
    else 
        return 0LL;
};

auto rangeXOR = [&](int L, int R) {

    if (L == R)
        return L;

    int prefixL = xorFrom1(L - 1);
    int prefixR = xorFrom1(R);

    return prefixL ^ prefixR;
};

auto getBinary = [&](int x) {

    string ans (64, '0');

    for (int i = 63; i >= 0; --i) {

        if ((x & (1LL << i)) != 0)
            ans[i] = '1'; 
    }

    reverse(ans.begin(), ans.end());
    return ans;
};

auto getDecimal = [&](string s) {

    int n = s.size();
    int ans = 0;

    reverse(s.begin(), s.end());

    for (int i = n - 1; i >= 0; --i) 
        ans |= ((s[i] - '0') * (1LL << i));
        
    return ans;
};