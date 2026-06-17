CREATE EXTENSION IF NOT EXISTS "uuid-ossp";

CREATE TABLE players (
    player_id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    handle VARCHAR(24) UNIQUE NOT NULL,
    email VARCHAR(255) UNIQUE NOT NULL,
    password_hash TEXT NOT NULL,
    region VARCHAR(16) NOT NULL DEFAULT 'us-east',
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE player_profiles (
    player_id UUID PRIMARY KEY REFERENCES players(player_id) ON DELETE CASCADE,
    level INT NOT NULL DEFAULT 1,
    xp BIGINT NOT NULL DEFAULT 0,
    credits INT NOT NULL DEFAULT 0,
    premium_currency INT NOT NULL DEFAULT 0,
    mmr_hidden INT NOT NULL DEFAULT 1000,
    rank_tier VARCHAR(24) NOT NULL DEFAULT 'Bronze I',
    rank_rr INT NOT NULL DEFAULT 0,
    last_ranked_match_at TIMESTAMPTZ
);

CREATE TABLE friendships (
    player_id UUID NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    friend_id UUID NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    status VARCHAR(16) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    PRIMARY KEY(player_id, friend_id)
);

CREATE TABLE parties (
    party_id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    owner_player_id UUID NOT NULL REFERENCES players(player_id),
    queue_type VARCHAR(16) NOT NULL,
    is_open BOOLEAN NOT NULL DEFAULT TRUE,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE party_members (
    party_id UUID NOT NULL REFERENCES parties(party_id) ON DELETE CASCADE,
    player_id UUID NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    joined_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    PRIMARY KEY(party_id, player_id)
);

CREATE TABLE matches (
    match_id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    mode VARCHAR(16) NOT NULL,
    queue_type VARCHAR(16) NOT NULL,
    map_name VARCHAR(64) NOT NULL,
    started_at TIMESTAMPTZ,
    ended_at TIMESTAMPTZ,
    winning_side VARCHAR(16),
    replay_uri TEXT
);

CREATE TABLE match_participants (
    match_id UUID NOT NULL REFERENCES matches(match_id) ON DELETE CASCADE,
    player_id UUID NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    team VARCHAR(16) NOT NULL,
    agent_id VARCHAR(64) NOT NULL,
    kills INT NOT NULL DEFAULT 0,
    deaths INT NOT NULL DEFAULT 0,
    assists INT NOT NULL DEFAULT 0,
    acs INT NOT NULL DEFAULT 0,
    PRIMARY KEY(match_id, player_id)
);

CREATE TABLE inventory_items (
    inventory_item_id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    player_id UUID NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    item_type VARCHAR(24) NOT NULL,
    item_id VARCHAR(64) NOT NULL,
    rarity VARCHAR(24) NOT NULL,
    acquired_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE store_catalog (
    item_id VARCHAR(64) PRIMARY KEY,
    item_type VARCHAR(24) NOT NULL,
    display_name VARCHAR(128) NOT NULL,
    price_credits INT NOT NULL,
    price_premium INT NOT NULL,
    is_active BOOLEAN NOT NULL DEFAULT TRUE
);
