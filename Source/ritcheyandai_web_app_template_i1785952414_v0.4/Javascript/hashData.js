function bytesToHex(bytes) {
    var output = "";
    var i = 0;
    for (i = 0; i < bytes.length; i++) { output += bytes[i].toString(16).padStart(2, "0"); }
    return output;
}
function md5ArrayBuffer(buffer) {
    var bytes = new Uint8Array(buffer), length = bytes.length, paddedLength = (((length + 8) >> 6) + 1) * 64;
    var data = new Uint8Array(paddedLength), view = new DataView(data.buffer), i = 0;
    data.set(bytes); data[length] = 128;
    view.setUint32(paddedLength - 8, (length * 8) >>> 0, true);
    view.setUint32(paddedLength - 4, Math.floor((length * 8) / 4294967296), true);
    var a0=1732584193,b0=4023233417,c0=2562383102,d0=271733878;
    var s=[7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21];
    var k=[]; for(i=0;i<64;i++){k[i]=Math.floor(Math.abs(Math.sin(i+1))*4294967296)>>>0;}
    for(var offset=0;offset<paddedLength;offset+=64){var m=[];for(i=0;i<16;i++){m[i]=view.getUint32(offset+i*4,true);}var a=a0,b=b0,c=c0,d=d0;
        for(i=0;i<64;i++){var f=0,g=0;if(i<16){f=(b&c)|((~b)&d);g=i;}else if(i<32){f=(d&b)|((~d)&c);g=(5*i+1)%16;}else if(i<48){f=b^c^d;g=(3*i+5)%16;}else{f=c^(b|(~d));g=(7*i)%16;}var temp=d;d=c;c=b;var sum=(a+f+k[i]+m[g])>>>0;b=(b+((sum<<s[i])|(sum>>>(32-s[i]))))>>>0;a=temp;}
        a0=(a0+a)>>>0;b0=(b0+b)>>>0;c0=(c0+c)>>>0;d0=(d0+d)>>>0;}
    var result=new Uint8Array(16), resultView=new DataView(result.buffer);resultView.setUint32(0,a0,true);resultView.setUint32(4,b0,true);resultView.setUint32(8,c0,true);resultView.setUint32(12,d0,true);return bytesToHex(result);
}
function hashArrayBuffer(buffer, algorithm) {
    if (algorithm == "MD5") { return Promise.resolve(md5ArrayBuffer(buffer)); }
    return window.crypto.subtle.digest(algorithm, buffer).then(function (result) { return bytesToHex(new Uint8Array(result)); });
}
function runHashExample() {
    var algorithm = document.getElementById("hash-algorithm").value;
    var stringInput = document.getElementById("hash-string");
    var fileInput = document.getElementById("hash-file");
    var output = document.getElementById("hash-output");
    var sourcePromise;
    output.textContent = "Creating hash...";
    if (fileInput.files.length > 0) { sourcePromise = fileInput.files[0].arrayBuffer(); }
    else { sourcePromise = Promise.resolve(new TextEncoder().encode(stringInput.value).buffer); }
    sourcePromise.then(function (buffer) { return hashArrayBuffer(buffer, algorithm); }).then(function (hash) { output.textContent = algorithm + ": " + hash; }).catch(function (error) { output.textContent = "Unable to create hash: " + error.message; });
}
