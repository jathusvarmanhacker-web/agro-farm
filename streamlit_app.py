import streamlit as st
if page == "Seller":

    st.header("Seller Dashboard")

    crop = st.text_input("Crop Name")

    harvest = st.number_input(
        "Harvest Days",
        min_value=1,
        max_value=365,
        value=90
    )

    crop_status = st.selectbox(
        "Crop Status",
        ["Need to Sell","Already Sold"]
    )

    st.subheader("Farm Status")

    if status == "FIRE":

        st.error("FIRE DETECTED")

    elif status == "MOTION":

        st.warning("MOTION DETECTED")

    else:

        st.success("FARM SAFE")

    st.metric("Soil Moisture", soil)
    st.metric("Water Level", water)
    st.metric("Ultrasonic 1", ultra1)
    st.metric("Ultrasonic 2", ultra2)

    st.subheader("Controls")

    if st.button("Motor ON"):
        st.success("Send MOTOR_ON to Arduino")

    if st.button("Motor OFF"):
        st.success("Send MOTOR_OFF to Arduino")

    if st.button("Buzzer ON"):
        st.success("Send BUZZER_ON to Arduino")

    if st.button("Buzzer OFF"):
        st.success("Send BUZZER_OFF to Arduino")

if page == "Buyer":

    st.header("Buyer Dashboard")

    st.write("Available Crops")

    st.table({
        'Crop':['Tomato','Corn','Chili'],
        'Status':['Need to Sell','Already Sold','Need to Sell']
    })

    st.subheader("Instructions")

    st.write("1. Water crops daily")
    st.write("2. Monitor soil moisture")
    st.write("3. Check water level")
