import streamlit as st
import firebase_admin
from firebase_admin import credentials, db
import pandas as pd
import datetime

st.set_page_config(page_title="LIV-GUARD Lite", layout="wide")

# Firebase init
if not firebase_admin._apps:
    cred = credentials.Certificate("serviceAccountKey.json")
    firebase_admin.initialize_app(cred, {
        'databaseURL': 'https://healthdetector-1fa06-default-rtdb.asia-southeast1.firebasedatabase.app/'
    })

# Fetch Data
ref = db.reference("liverData")
data = ref.get()

st.title("🩺 LIV-GUARD Lite – Live PHC Monitoring")

if data:

    records = []

    for date in data:
        for patient in data[date]:
            for time in data[date][patient]:
                row = data[date][patient][time]
                row["patient"] = patient
                records.append(row)

    df = pd.DataFrame(records)

    # Latest record
    latest = df.iloc[-1]

    col1, col2, col3 = st.columns(3)

    col1.metric("SpO2", latest["SpO2"])
    col2.metric("NH3", latest["NH3"])
    col3.metric("Risk Score", latest["RISK"])

    if latest["status"] == "HIGH":
        st.error("HIGH RISK 🚨")

    elif latest["status"] == "MEDIUM":
        st.warning("MEDIUM RISK ⚠")

    else:
        st.success("SAFE ✅")

    st.divider()

    st.subheader("📊 Risk Trend")
    st.line_chart(df["RISK"])

else:
    st.warning("No data available in Firebase")