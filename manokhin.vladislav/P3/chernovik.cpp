int arr[10000] = {0};
size_t p = 0, cnt = 0;
long long n = 0, m = 0;

while (input >> n >> m) {
  arr[p++] = n;
  arr[p++] = m;
  for (size_t i = 0; i < n * m; i++) {
    if (!(input >> arr[p++])) {
      std::cerr << "Bad input" << '\n';
      return 2;
    }
  }
  cnt++;
}

if (!input.eof()) {
  std::cerr << "Bad input" << '\n';
  return 2;
}

int matrix[10000] = {0};
p = 0;
for (size_t i = 0; i < cnt; i++) {
  n = arr[p++];
  m = arr[p++];
  copy(n * m, arr + p, matrix);
  p += n * m;

  lft_bot_cnt(matrix, n, m, m, (n - 1) * m, 1);

  output << n << ' ' << m;
  outputArr(output, matrix, n * m);
  output << '\n';
}
p = 0;
for (size_t i = 0; i < cnt; i++) {
  n = arr[p++];
  m = arr[p++];
  copy(n * m, arr + p, matrix);
  p += n * m;

  fll_inc_wav(matrix, n, m, m, 0, 1);

  output << n << ' ' << m;
  outputArr(output, matrix, n * m);
  output << '\n';
}
}
else if (== '2' && argv[1][1] == '\0')
{
  int *arr = nullptr;
  size_t n = 0, m = 0, p = 0, cnt = 0;

  while (input >> n >> m) {
    try {
      arr = extendArr(n, m, p, arr);
    } catch (std::bad_alloc &) {
      std::cerr << "Bad alloc" << '\n';
      delete[] arr;
      return 2;
    }

    arr[p++] = n;
    arr[p++] = m;

    for (size_t i = 0; i < n * m; i++) {
      if (!(input >> arr[p++])) {
        std::cerr << "Bad input" << '\n';
        delete[] arr;
        return 2;
      }
    }
    cnt++;
  }

  if (!input.eof()) {
    std::cerr << "Bad input" << '\n';
    delete[] arr;
    return 2;
  }

  int *matrix = nullptr;
  p = 0;
  for (size_t i = 0; i < cnt; i++) {
    n = arr[p++];
    m = arr[p++];
    try {
      matrix = new int[n * m];
    } catch (const std::bad_alloc &) {
      std::cerr << "Bad alloc" << '\n';
      delete[] arr;
      return 2;
    }
    copy(n * m, arr + p, matrix);
    p += n * m;

    lft_bot_cnt(matrix, static_cast< long long >(n), static_cast< long long >(m), m, (n - 1) * m, 1);

    output << n << ' ' << m;
    outputArr(output, matrix, n * m);
    delete[] matrix;
  }

  p = 0;
  for (size_t i = 0; i < cnt; i++) {
    n = arr[p++];
    m = arr[p++];
    try {
      matrix = new int[n * m];
    } catch (const std::bad_alloc &) {
      std::cerr << "Bad alloc" << '\n';
      delete[] arr;
      return 2;
    }
    copy(n * m, arr + p, matrix);
    p += n * m;

    fll_inc_wav(matrix, static_cast< long long >(n), static_cast< long long >(m), m, 0, 1);

    output << n << ' ' << m;
    outputArr(output, matrix, n * m);
    delete[] matrix;
  }

  delete[] arr;
}
else
{
  if (argv[1][0] >= '0' && argv[1][0] <= '9') {
    std::cerr << "First parameter is out of range" << '\n';
  } else {
    std::cerr << "First parameter is not a number" << '\n';
  }
  return 1;
}
