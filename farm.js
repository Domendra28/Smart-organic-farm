const tl=  gsap.timeline();


tl.from(".hero-content h1",{
    x:-200,
    opacity:0,
    color:"red",
    duration:2,
    delay:0.5,
    scrub:true
})

tl.from(".hero-content h2",{
    x:200,
    opacity:0,
    duration:1,
    delay:0.5,
    scrub:true
})
tl.from(".hero-content h3,a",{
    x:200,
    opacity:0,
    duration:1.2,
    delay:0.5,
    scrub:true
})











gsap.from(".veg-card", {
        // --- ScrollTrigger Settings ---
        scrollTrigger: {
            trigger: ".listing-section", // The container that triggers the animation
            start: "top 75%",            // Animation starts when the top of the section hits 75% of the viewport height
            toggleActions: "play none none reverse", // Play on scroll down, reverse on scroll up (optional)
            //  markers: true,   
             scrub:true         // Uncomment this line to see debug markers on screen
        },

        // --- Animation Properties ---
        y: 100,             // Start 100px below their final position
        opacity: 0,         // Start completely invisible
        duration: 1,        // Animation takes 1 second per card
        stagger: 0.3,       // Wait 0.3 seconds between each card (The "One after Other" effect)
        ease: "power3.out"  // Smooth easing function (starts fast, ends slow)
    });