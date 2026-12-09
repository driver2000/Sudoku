FROM debian:trixie-slim AS build
ARG TARGETARCH
ARG MARCH
RUN apt-get update && apt-get install -y --no-install-recommends g++ && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY sudoku.cpp sudoku.h progressbar.h ./
RUN set -eu; \
    if [ -z "${MARCH:-}" ]; then \
      case "${TARGETARCH:-}" in \
        amd64) MARCH=x86-64 ;; \
        arm64) MARCH=armv8-a ;; \
        *) echo "MARCH non impostato per l'architettura ${TARGETARCH:-sconosciuta}" >&2; exit 1 ;; \
      esac; \
    fi; \
    echo "g++ -march=$MARCH"; \
    g++ -std=c++26 -march="$MARCH" -O2 -Wall -Wextra -Wpedantic -Werror -o sudoku sudoku.cpp

FROM debian:trixie-slim
WORKDIR /sudoku
COPY --from=build /src/sudoku /usr/local/bin/sudoku
COPY sudoku.su .
ENTRYPOINT ["sudoku"]
