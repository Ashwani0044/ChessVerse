## ChessVerse

# Project Structure

    ChessVerse/
    │
    ├── chess-engine/          # C++ chess engine
    │   ├── include/
    │   ├── src/
    │   ├── tests/
    │   └── CMakeLists.txt
    │
    ├── backend/               # Python FastAPI
    │   ├── app/
    │   │   ├── routes/
    │   │   ├── websocket/
    │   │   ├── services/
    │   │   ├── models/
    │   │   └── database/
    │   └── requirements.txt
    │
    ├── frontend/              # React
    │   └── src/
    │       ├── components/
    │       ├── pages/
    │       ├── hooks/
    │       └── services/
    │
    ├── docs/
    └── README.md