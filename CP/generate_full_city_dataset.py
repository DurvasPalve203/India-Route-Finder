#!/usr/bin/env python3
"""
generate_full_city_dataset.py (Offline Final Version)

Purpose:
  - Fetch up to N Indian cities from GeoNames (city name, latitude, longitude).
  - Compute pairwise distances between nearby cities using the Haversine formula.
  - Save the distances in a bidirectional CSV file: indian-cities-dataset.csv (Origin, Destination, Distance).
  - Update templates/index.html with all city coordinates.

This version does not use external routing APIs (like OpenRouteService).
It is fully offline, faster, and suitable for academic or DSA-focused graph projects.
"""

import requests
import csv
import math
import json
import re
import sys
from pathlib import Path

# ----------------- CONFIG -----------------
GEO_NAMES_USERNAME = "niharika240106"   # GeoNames username
N_CITIES = 50                  # number of cities to fetch (max 500)
K_NEIGHBORS = 6                         # number of nearest neighbours per city
CSV_PATH = "indian-cities-dataset.csv"
INDEX_HTML_PATH = "templates/index.html"
# ------------------------------------------

GEONAMES_URL = "http://api.geonames.org/searchJSON"


def haversine_km(a, b):
    """Compute the great-circle distance between two coordinates (in km)."""
    R = 6371.0
    lat1, lon1 = math.radians(a[0]), math.radians(a[1])
    lat2, lon2 = math.radians(b[0]), math.radians(b[1])
    dlat = lat2 - lat1
    dlon = lon2 - lon1
    h = math.sin(dlat / 2) ** 2 + math.cos(lat1) * math.cos(lat2) * math.sin(dlon / 2) ** 2
    return round(2 * R * math.asin(math.sqrt(h)), 1)


def fetch_geonames_cities(username, max_rows=500):
    """Fetch a list of Indian cities and their coordinates from GeoNames."""
    print(f"Fetching up to {max_rows} Indian cities from GeoNames (username={username})...")
    params = {
        "country": "IN",
        "featureClass": "P",
        "maxRows": max_rows,
        "orderby": "population",
        "username": username
    }
    r = requests.get(GEONAMES_URL, params=params, timeout=30)
    r.raise_for_status()
    data = r.json()
    geos = data.get("geonames", [])
    cities = []
    for item in geos:
        name = item.get("name")
        lat = item.get("lat")
        lng = item.get("lng")
        if name and lat and lng:
            cities.append((name.strip(), float(lat), float(lng)))
    print(f"Fetched {len(cities)} cities from GeoNames.")
    return cities


def safe_write_csv(path, rows, header=("Origin", "Destination", "Distance")):
    """Write city-to-city distance data to a CSV file."""
    print(f"Writing {len(rows)} rows to {path} (overwriting)...")
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(header)
        writer.writerows(rows)
    print("CSV saved successfully.")


def update_index_html_with_coords(html_path, coords_map):
    """Update the cityCoords block in index.html with the latest city coordinates."""
    p = Path(html_path)
    if not p.exists():
        print(f"index.html not found at {html_path}. Skipping update.")
        return False

    html = p.read_text(encoding="utf-8")
    entries = [f'"{city}": [{lat}, {lon}]' for city, (lat, lon) in sorted(coords_map.items())]
    block_body = ",\n  ".join(entries)
    new_block = f"const cityCoords = {{\n  {block_body}\n}};"

    pattern = re.compile(r"const\s+cityCoords\s*=\s*\{.*?\}\s*;", flags=re.DOTALL)
    if pattern.search(html):
        html_new = pattern.sub(new_block, html)
        print("Replaced existing cityCoords block inside index.html.")
    else:
        html_new = html + f"\n<script>\n{new_block}\n</script>\n"
        print("Appended new cityCoords block at end of file.")

    p.write_text(html_new, encoding="utf-8")
    return True


def main():
    """Main function: Fetch cities, compute distances, and update files."""
    geonames = fetch_geonames_cities(GEO_NAMES_USERNAME, max_rows=N_CITIES)
    if not geonames:
        print("No cities fetched. Exiting.")
        return

    city_coords = {name: (lat, lon) for name, lat, lon in geonames}
    print(f"Using {len(city_coords)} unique city names.")

    all_cities = list(city_coords.keys())

    print("Computing nearest neighbors and distances using the Haversine formula...")
    rows = []
    for i, c1 in enumerate(all_cities):
        base = city_coords[c1]
        dists = []
        for j, c2 in enumerate(all_cities):
            if i == j:
                continue
            d = haversine_km(base, city_coords[c2])
            dists.append((d, c2))
        dists.sort(key=lambda x: x[0])
        nearest = dists[:K_NEIGHBORS]

        for d, c2 in nearest:
            rows.append([c1, c2, d])
            rows.append([c2, c1, d])

    safe_write_csv(CSV_PATH, rows)
    update_index_html_with_coords(INDEX_HTML_PATH, city_coords)

    print("\nProcess completed successfully.")
    print("Distances computed using the Haversine formula.")
    print(f"CSV file saved at: {CSV_PATH}")
    print(f"City coordinates updated in: {INDEX_HTML_PATH}")


if __name__ == "__main__":
    main()
